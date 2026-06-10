#include "pomodoro.h"
#include <stdio.h>

// colours
#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_BLUE "\x1b[34m"
#define ANSI_COLOR_CYAN "\x1b[36m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_RESET "\x1b[0m"

int get_work_minutes() { return 25; }
int get_cycles() {
  int r;
  printf("How many repeats:");
  scanf("%d", &r);
  printf("\n");
  return r;
}
int get_break_minutes() { return 5; }

void display_time(int w, int b) {

  printf("\n");
  printf(ANSI_COLOR_GREEN "Work minutes:" ANSI_COLOR_RED "%d" ANSI_COLOR_RESET
                          "\n",
         w);
  printf(ANSI_COLOR_GREEN "Break minutes:" ANSI_COLOR_RED "%d" ANSI_COLOR_RESET
                          "\n",
         b);
}
