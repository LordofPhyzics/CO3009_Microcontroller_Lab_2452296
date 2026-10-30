#ifndef INC_LED_DISPLAY_H_
#define INC_LED_DISPLAY_H_

#include "main.h"

#define TRAFFIC_LED_ON   GPIO_PIN_SET
#define TRAFFIC_LED_OFF  GPIO_PIN_RESET

#define EN_ON            GPIO_PIN_RESET
#define EN_OFF           GPIO_PIN_SET

extern int led_buffer[4];
extern int index_led;

void display7SEG(int num);
void update7SEG(int index);
void updateClockBuffer(int val_road1, int val_road2);
void clearAllTrafficLeds(void);
void setTrafficRoad1(int red, int yellow, int green);
void setTrafficRoad2(int red, int yellow, int green);
void toggleRedLeds(void);
void toggleYellowLeds(void);
void toggleGreenLeds(void);
void setAllTrafficLeds(int state);
void toggleAllTrafficLeds(void);

#endif /* INC_LED_DISPLAY_H_ */
