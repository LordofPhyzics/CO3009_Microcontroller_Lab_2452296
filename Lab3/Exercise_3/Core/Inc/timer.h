#ifndef INC_TIMER_H_
#define INC_TIMER_H_

#define TIMER_CYCLE 10 // interupt 10ms

void setTimer1(int duration); // Timer  LED traffic
void setTimer2(int duration); // Timer  LED segment (250ms)
void setTimer3(int duration); // Timer led red 2Hz (250ms)
void timerRun(void);

extern int timer1_flag;
extern int timer2_flag;
extern int timer3_flag;


#endif /* INC_TIMER_H_ */
