#include "pomodoro.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

// colours
#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_BLUE "\x1b[34m"
#define ANSI_COLOR_CYAN "\x1b[36m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_RESET "\x1b[0m"

int get_work_minutes() { return 0; }

int get_cycles() {
  int r;
  printf("How many repeats: ");
  if (scanf("%d", &r) != 1) {
    fprintf(stderr, "Please enter a whole number.\n");
    return -1;
  }
  return r;
}

int get_break_minutes() { return 5; }

void display_time(int seconds, int working, int paused) {
  int mins = seconds / 60;
  int secs = seconds % 60;
  char *mode = working ? "Work" : "Break";
  char *status = paused ? "◼" : "▶";

  char time_str[50];
  snprintf(time_str, sizeof(time_str), "%s: %02d:%02d %s \n", mode, mins, secs,
           status);

  int padding = (E.screencols - strlen(time_str)) / 2;
  if (padding < 0)
    padding = 0;

  char cursor_pos[20];
  snprintf(cursor_pos, sizeof(cursor_pos), "\x1b[10;%dH", padding + 1);
  write(STDOUT_FILENO, cursor_pos, strlen(cursor_pos));
  write(STDOUT_FILENO, "\x1b[2K", 4);
  write(STDOUT_FILENO, time_str, strlen(time_str));
}
