#include "pomodoro.h"
#include <stdio.h>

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

  printf(ANSI_COLOR_GREEN "Work minutes:" ANSI_COLOR_RED "%d" ANSI_COLOR_RESET
                          "\n",
         w);
  printf(ANSI_COLOR_GREEN "Break minutes:" ANSI_COLOR_RED "%d" ANSI_COLOR_RESET
                          "\n",
         b);
}
