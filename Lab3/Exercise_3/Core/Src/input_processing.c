#include "input_processing.h"
#include "input_reading.h"
#include "led_display.h"
#include "timer.h"

enum SystemMode {
    MODE_1_NORMAL = 1,
    MODE_2_MODIFY_RED = 2,
    MODE_3_MODIFY_YELLOW = 3,
    MODE_4_MODIFY_GREEN = 4,
	MODE_ALERT_UNBALANCED = 5
};

enum TrafficState {
    AUTO_RED1_GREEN2 = 0,
    AUTO_RED1_YELLOW2 = 1,
    AUTO_GREEN1_RED2 = 2,
    AUTO_YELLOW1_RED2 = 3
};

static enum SystemMode current_mode = MODE_1_NORMAL;
static enum TrafficState traffic_state = AUTO_RED1_GREEN2;

static int time_red = 5;
static int time_yellow = 2;
static int time_green = 3;

static int count_road1 = 5;
static int count_road2 = 3;
static int temp_value = 5;

static unsigned char prev_button_state[NUM_OF_BUTTONS] = {0, 0, 0};

static unsigned char is_button_just_pressed(unsigned char index) {
    unsigned char current = is_button_pressed(index);
    unsigned char just_pressed = (current == 1 && prev_button_state[index] == 0);
    prev_button_state[index] = current;
    return just_pressed;
}
static unsigned char is_traffic_time_valid(void) {
    return (time_red == (time_green + time_yellow));
}
static void start_mode_1(void) {
    current_mode = MODE_1_NORMAL;
    traffic_state = AUTO_RED1_GREEN2;
    count_road1 = time_red;
    count_road2 = time_green;

    setTrafficRoad1(1, 0, 0);
    setTrafficRoad2(0, 0, 1);
    updateClockBuffer(count_road1, count_road2);
    setTimer1(1000);
}

void fsm_init(void) {
    start_mode_1();
    index_led = 0;
    update7SEG(index_led);
    setTimer2(250);
}

static void run_normal_traffic_fsm(void) {
    if (timer1_flag == 1) {
        setTimer1(1000);
        count_road1--;
        count_road2--;

        switch (traffic_state) {
            case AUTO_RED1_GREEN2:
                if (count_road2 <= 0) {
                    traffic_state = AUTO_RED1_YELLOW2;
                    count_road2 = time_yellow;
                    setTrafficRoad1(1, 0, 0);
                    setTrafficRoad2(0, 1, 0);
                }
                break;

            case AUTO_RED1_YELLOW2:
                if (count_road2 <= 0) {
                    traffic_state = AUTO_GREEN1_RED2;
                    count_road1 = time_green;
                    count_road2 = time_red;
                    setTrafficRoad1(0, 0, 1);
                    setTrafficRoad2(1, 0, 0);
                }
                break;

            case AUTO_GREEN1_RED2:
                if (count_road1 <= 0) {
                    traffic_state = AUTO_YELLOW1_RED2;
                    count_road1 = time_yellow;
                    setTrafficRoad1(0, 1, 0);
                    setTrafficRoad2(1, 0, 0);
                }
                break;

            case AUTO_YELLOW1_RED2:
                if (count_road1 <= 0) {
                    traffic_state = AUTO_RED1_GREEN2;
                    count_road1 = time_red;
                    count_road2 = time_green;
                    setTrafficRoad1(1, 0, 0);
                    setTrafficRoad2(0, 0, 1);
                }
                break;

            default:
                start_mode_1();
                break;
        }
        updateClockBuffer(count_road1, count_road2);
    }
}

void fsm_for_input_processing(void) {
    if (timer2_flag == 1) {
        setTimer2(250);
        index_led = (index_led + 1) % 4;
        update7SEG(index_led);
    }

    unsigned char btn1_mode = is_button_just_pressed(BUTTON_1_MODE);
    unsigned char btn2_inc  = is_button_just_pressed(BUTTON_2_INCREASE);
    unsigned char btn3_set  = is_button_just_pressed(BUTTON_3_SET);

    switch (current_mode) {
        case MODE_1_NORMAL:
            run_normal_traffic_fsm();
            if (btn1_mode) {
                current_mode = MODE_2_MODIFY_RED;
                temp_value = time_red;
                clearAllTrafficLeds();
                setTrafficRoad1(1, 0, 0);
                setTrafficRoad2(1, 0, 0);
                updateClockBuffer(2, temp_value);
                setTimer3(250);
            }
            break;

        case MODE_2_MODIFY_RED:
            if (timer3_flag == 1) {
                setTimer3(250);
                toggleRedLeds();
            }
            if (btn2_inc) {
                temp_value++;
                if (temp_value > 99) temp_value = 1;
                updateClockBuffer(2, temp_value);
            }
            if (btn3_set) {
                time_red = temp_value;
            }
            if (btn1_mode) {
                current_mode = MODE_3_MODIFY_YELLOW;
                temp_value = time_yellow;
                clearAllTrafficLeds();
                setTrafficRoad1(0, 1, 0);
                setTrafficRoad2(0, 1, 0);
                updateClockBuffer(3, temp_value);
                setTimer3(250);
            }
            break;

        case MODE_3_MODIFY_YELLOW:
            if (timer3_flag == 1) {
                setTimer3(250);
                toggleYellowLeds();
            }
            if (btn2_inc) {
                temp_value++;
                if (temp_value > 99) temp_value = 1;
                updateClockBuffer(3, temp_value);
            }
            if (btn3_set) {
                time_yellow = temp_value;
            }
            if (btn1_mode) {
                current_mode = MODE_4_MODIFY_GREEN;
                temp_value = time_green;
                clearAllTrafficLeds();
                setTrafficRoad1(0, 0, 1);
                setTrafficRoad2(0, 0, 1);
                updateClockBuffer(4, temp_value);
                setTimer3(250);
            }
            break;

        case MODE_4_MODIFY_GREEN:
            if (timer3_flag == 1) {
                setTimer3(250);
                toggleGreenLeds();
            }
            if (btn2_inc) {
                temp_value++;
                if (temp_value > 99) temp_value = 1;
                updateClockBuffer(4, temp_value);
            }
            if (btn3_set) {
                time_green = temp_value;
            }
            if (btn1_mode) {
            	if (is_traffic_time_valid()) {
            	            start_mode_1(); // If valid ->back to Mode 1
            	} else {
            	        // Invalid
            	        current_mode = MODE_ALERT_UNBALANCED;
            	        setAllTrafficLeds(1);    // ON 12 leds
            	        updateClockBuffer(0, 0); // 4 LED 7 : 00 00
            	        setTimer1(2000);         // warning in  2 sec (2000ms)
            	        setTimer3(250);          // f= 2Hz (250ms)
            	       }
            }
            break;

        case MODE_ALERT_UNBALANCED:
                   if (timer3_flag == 1) {
                       setTimer3(250);
                       toggleAllTrafficLeds();
                   }
                   // Back to Mode 2
                   if (timer1_flag == 1 || btn1_mode) {
                       current_mode = MODE_2_MODIFY_RED;
                       temp_value = time_red;
                       clearAllTrafficLeds();
                       setTrafficRoad1(1, 0, 0);
                       setTrafficRoad2(1, 0, 0);
                       updateClockBuffer(2, temp_value);
                       setTimer3(250);
                   }
                   break;
        default:
            start_mode_1();
            break;
    }
}
