/*** includes ***/
#include "pomodoro.h"
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

/*** defines ***/

#define POMME_VERSION "0.01"

// colours
#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_BLUE "\x1b[34m"
#define ANSI_COLOR_CYAN "\x1b[36m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_RESET "\x1b[0m"

struct termios orig_termios;

void die(const char *s) {
  perror(s);
  exit(1);
}

struct screenConfig {
  struct termios orig_termios;
  int screenrows;
  int screencols;
};
struct screenConfig E;

void disableRawMode() {
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &E.orig_termios) == -1)
    die("tcsetattr");
}

void enableRawMode() {
  if (tcgetattr(STDIN_FILENO, &E.orig_termios) == -1)
    die("tcgetattr");
  atexit(disableRawMode);
  struct termios raw = E.orig_termios;
  raw.c_lflag &= ~(ECHO | ICANON);
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1)
    die("tcsetattr");
}

char readKey() {
  int nread;
  char c;
  while ((nread = read(STDIN_FILENO, &c, 1)) != 1) {
    if (nread == -1 && errno != EAGAIN)
      die("read");
  }
  return c;
}

int getWindowSize(int *rows, int *cols) {
  struct winsize ws;
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0) {
    return -1;
  } else {
    *cols = ws.ws_col;
    *rows = ws.ws_row;
    return 0;
  }
}

void drawTitle(void) {
  char *lines[] = {
      "██████   ██████  ███    ███ ███    ███ ███████ ",
      "██   ██ ██    ██ ████  ████ ████  ████ ██      ",
      "██████  ██    ██ ██ ████ ██ ██ ████ ██ █████   ",
      "██      ██    ██ ██  ██  ██ ██  ██  ██ ██      ",
      "██       ██████  ██      ██ ██      ██ ███████ ",
  };

  int nlines = sizeof(lines) / sizeof(lines[0]);
  int longest = 47;
  int y0 = (E.screenrows - nlines) / 10;
  if (y0 < 0)
    y0 = 0;

  for (int i = 0; i < y0; i++) {
    write(STDOUT_FILENO, "\r\n", 2);
  }
  write(STDOUT_FILENO, ANSI_COLOR_CYAN, strlen(ANSI_COLOR_CYAN));

  int padding = (E.screencols / 2) - longest / 2;

  for (int i = 0; i < nlines; i++) {
    write(STDOUT_FILENO, "\r", 1);
    for (int s = 0; s < padding; s++) {
      write(STDOUT_FILENO, " ", 1);
    }
    write(STDOUT_FILENO, lines[i], strlen(lines[i]));
    write(STDOUT_FILENO, "\r\n", 2);
  }

  write(STDOUT_FILENO, ANSI_COLOR_RESET, strlen(ANSI_COLOR_RESET));
}

void refreshScreen(void) {

  write(STDOUT_FILENO, "\x1b[2J", 4);
  write(STDOUT_FILENO, "\x1b[H", 3);
  drawTitle();
}

/*** input ***/
void processKeypress() {
  char c = readKey();

  if (c == 'q') {
    exit(0);
  }
}

/*** init ***/

void init() {
  if (getWindowSize(&E.screenrows, &E.screencols) == -1)
    die("getWindowSize");
}

int main(void) {
  int cycles = 0;
  while (cycles < 1) {
    cycles = get_cycles();
  }
  int workMin = get_work_minutes(cycles);
  int breakMin = get_break_minutes(cycles);
  enableRawMode();
  printf("\033]0;Pomme\007");
  fflush(stdout);
  init();
  while (1) {
    while (cycles != 0) {
      refreshScreen();
      display_time(workMin, breakMin);
      processKeypress();
    }
  }
  return 0;
}
