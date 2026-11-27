#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define TIMER_CYCLE 10  // Chu kỳ ngắt TIM2 = 10ms

extern volatile int timer1_flag; // Timer 1: Timeout 3000ms chờ !OK#
extern volatile int timer2_flag; // Timer 2: Nhấp nháy LED PA5 mỗi 500ms

void setTimer1(int duration);
void setTimer2(int duration);
void timerRun(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
