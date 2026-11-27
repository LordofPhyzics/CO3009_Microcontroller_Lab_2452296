#include "software_timer.h"

static volatile int timer1_counter = 0;
volatile int timer1_flag = 0;

static volatile int timer2_counter = 0;
volatile int timer2_flag = 0;

void setTimer1(int duration) {
    timer1_flag = 0;
    timer1_counter = duration / TIMER_CYCLE;
}

void setTimer2(int duration) {
    timer2_flag = 0;
    timer2_counter = duration / TIMER_CYCLE;
}

void timerRun(void) {
    if (timer1_counter > 0) {
        timer1_counter--;
        if (timer1_counter <= 0) {
            timer1_flag = 1;
        }
    }
    if (timer2_counter > 0) {
        timer2_counter--;
        if (timer2_counter <= 0) {
            timer2_flag = 1;
        }
    }
}
