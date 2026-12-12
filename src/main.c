/*** includes ***/
#include "pomodoro.h"
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <time.h>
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
struct timespec remaining;
volatile sig_atomic_t paused = 0;
struct screenConfig E;
int sessions = 0;

void die(const char *s) {
  perror(s);
  exit(1);
}

void disableRawMode() {
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &E.orig_termios) == -1)
    die("tcsetattr");

  write(STDOUT_FILENO, "\x1b[?25h", 6); // show cursor
}

void enableRawMode() {
  if (tcgetattr(STDIN_FILENO, &E.orig_termios) == -1)
    die("tcgetattr");
  atexit(disableRawMode);
  write(STDOUT_FILENO, "\x1b[2J", 4);
  struct termios raw = E.orig_termios;
  raw.c_lflag &= ~(ECHO | ICANON);
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1)
    die("tcsetattr");

  int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
  fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
  write(STDOUT_FILENO, "\x1b[?25l", 6); // hide cursor
}

char readKey() {
  int nread;
  char c;
  while ((nread = read(STDIN_FILENO, &c, 1)) != 1) {
    if (nread == -1 && errno != EAGAIN) {
      die("read");
    }
    return '\0'; // will return null when no character is pressed so it doesnt
                 // break the loop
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
  // clear screen move cursor to top left
  write(STDOUT_FILENO, "\x1b[2J", 4);
  write(STDOUT_FILENO, "\x1b[H", 3);
  drawTitle();
}

void sendNotification(int working) {
  if (system("command -v terminal-notifier >/dev/null 2>&1") != 0) {
    return;
  }
  if (working) {
    system("terminal-notifier -title 'Work Complete' "
           "-message 'You can take your break.' "
           "-sound default");
  } else {
    system("terminal-notifier -title 'Break Complete' "
           "-message 'Time to get back to work.' "
           "-sound default");
  }
}

void toggle_pause() { paused ^= 1; }

/*** input ***/
void processKeypress(int *time) {
  char c = readKey();
  if (c == 'q') {
    printf("You completed %d sessions!\n", sessions);
    exit(0);
  } else if (c == 'p') {
    paused ^= 1;
  } else if (c == 'n') { // ends the current session
    *time = 0;
  }
}

/*** init ***/

void init() {
  if (getWindowSize(&E.screenrows, &E.screencols) == -1)
    die("getWindowSize");

  // signal handler
  struct sigaction sa;
  sa.sa_handler = toggle_pause;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;
  if (sigaction(SIGUSR2, &sa, NULL) == -1) {
    die("sigaction");
  }
}

static int parse_int(const char *text, int *value) {
  char *end;
  errno = 0;
  long parsed = strtol(text, &end, 10);

  if (text == end || *end != '\0' || errno == ERANGE || parsed <= 0 ||
      parsed > 2147483647) {
    return -1;
  }
  *value = (int)parsed;
  return 0;
}

int main(int argc, char **argv) {
  int workMin = DEFAULT_WORK_MINUTES;
  int breakMin = DEFAULT_BREAK_MINUTES;
  int cycles = DEFAULT_REPEATS;

  int option;
  while ((option = getopt(argc, argv, "w:b:r:")) != -1) {
    int *setting = NULL;

    switch (option) {
    case 'w':
      setting = &workMin;
      break;
    case 'b':
      setting = &breakMin;
      break;
    case 'r':
      setting = &cycles;
      break;
    default:
      fprintf(stderr,
              "Usage: %s [-w work_minutes] [-b break_minutes] "
              "[-r repeats]\n",
              argv[0]);
      return 1;
    }
    if (parse_int(optarg, setting) != 0) {
      fprintf(stderr, "Option -%c requires a positive whole number.\n", option);
      return 1;
    }
  }
  if (optind != argc) {
    fprintf(stderr,
            "Usage: %s [-w work_minutes] [-b break_minutes] "
            "[-r repeats]\n",
            argv[0]);
    return 1;
  }

  if (workMin <= 0 || breakMin <= 0) {
    fprintf(stderr, "Please ensure times are bigger than 0.\n");
    return -1;
  }
  int time = workMin * 60;
  int working = 1; // 1 = work 0 = break
  int last_paused = 0;
  if (cycles <= 0) {
    fprintf(stderr, "Please enter a whole number bigger than 0.\n");
    return -1;
  }
  enableRawMode();
  printf("\033]0;Pomme\007");
  fflush(stdout);
  init();
  refreshScreen();
  while (cycles != 0) {
    if (!paused || last_paused != paused) {
      display_time(time, working, paused);
      last_paused = paused;
    }

    processKeypress(&time);

    if (time != 0) {
      if (!paused) {
        time -= 1;
        struct timespec sleep_time = {.tv_sec = 1, .tv_nsec = 0};
        nanosleep(&sleep_time, NULL);
      }
    } else {
      sendNotification(working);
      if (working) {
        sessions += 1;
        cycles -= 1;
        if (cycles == 0) {
          break;
        }
        time = breakMin * 60;
        working = 0;
      } else {
        time = workMin * 60;
        working = 1;
      }
    }
  }
  printf("You completed %d sessions!\n", sessions);
  return 0;
}
