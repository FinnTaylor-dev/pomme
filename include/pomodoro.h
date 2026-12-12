#ifndef POMODORO_H
#define POMODORO_H
#include <termios.h>
#include <unistd.h>
#include <string.h>

struct screenConfig {
    struct termios orig_termios;
    int screenrows;
    int screencols;
};

extern struct screenConfig E;

int get_work_minutes();
int get_break_minutes();
int get_cycles();
void display_time(int seconds, int working, int paused);


#endif
