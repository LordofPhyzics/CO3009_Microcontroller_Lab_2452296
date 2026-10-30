#include "led_display.h"

int led_buffer[4] = {0, 0, 0, 0};
int index_led = 0;

static const uint8_t segment_code[10] = {
    0x40, // 0
    0x79, // 1
    0x24, // 2
    0x30, // 3
    0x19, // 4
    0x12, // 5
    0x02, // 6
    0x78, // 7
    0x00, // 8
    0x10  // 9
};

void display7SEG(int num) {
    if (num < 0 || num > 9) {
        HAL_GPIO_WritePin(GPIOA, SEG0_Pin | SEG1_Pin | SEG2_Pin | SEG3_Pin |
                                 SEG4_Pin | SEG5_Pin | SEG6_Pin, GPIO_PIN_SET);
        return;
    }
    uint8_t code = segment_code[num];
    HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, (code & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, (code & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, (code & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, (code & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, (code & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, (code & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, (code & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void update7SEG(int index) {
    HAL_GPIO_WritePin(GPIOB, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, EN_OFF);

    switch (index) {
        case 0:
            display7SEG(led_buffer[0]);
            HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, EN_ON);
            break;
        case 1:
            display7SEG(led_buffer[1]);
            HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, EN_ON);
            break;
        case 2:
            display7SEG(led_buffer[2]);
            HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, EN_ON);
            break;
        case 3:
            display7SEG(led_buffer[3]);
            HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, EN_ON);
            break;
        default:
            break;
    }
}

void updateClockBuffer(int val_road1, int val_road2) {
    if (val_road1 < 0) val_road1 = 0;
    if (val_road2 < 0) val_road2 = 0;

    led_buffer[0] = (val_road1 / 10) % 10;
    led_buffer[1] = val_road1 % 10;
    led_buffer[2] = (val_road2 / 10) % 10;
    led_buffer[3] = val_road2 % 10;
}

void clearAllTrafficLeds(void) {
    HAL_GPIO_WritePin(GPIOA, RED1_Pin | YEL1_Pin | GRE1_Pin |
                             RED2_Pin | YEL2_Pin | GRE2_Pin, TRAFFIC_LED_OFF);
}

void setTrafficRoad1(int red, int yellow, int green) {
    HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, red ? TRAFFIC_LED_ON : TRAFFIC_LED_OFF);
    HAL_GPIO_WritePin(YEL1_GPIO_Port, YEL1_Pin, yellow ? TRAFFIC_LED_ON : TRAFFIC_LED_OFF);
    HAL_GPIO_WritePin(GRE1_GPIO_Port, GRE1_Pin, green ? TRAFFIC_LED_ON : TRAFFIC_LED_OFF);
}

void setTrafficRoad2(int red, int yellow, int green) {
    HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, red ? TRAFFIC_LED_ON : TRAFFIC_LED_OFF);
    HAL_GPIO_WritePin(YEL2_GPIO_Port, YEL2_Pin, yellow ? TRAFFIC_LED_ON : TRAFFIC_LED_OFF);
    HAL_GPIO_WritePin(GRE2_GPIO_Port, GRE2_Pin, green ? TRAFFIC_LED_ON : TRAFFIC_LED_OFF);
}

void toggleRedLeds(void) {
    HAL_GPIO_TogglePin(RED1_GPIO_Port, RED1_Pin);
    HAL_GPIO_TogglePin(RED2_GPIO_Port, RED2_Pin);
}

void toggleYellowLeds(void) {
    HAL_GPIO_TogglePin(YEL1_GPIO_Port, YEL1_Pin);
    HAL_GPIO_TogglePin(YEL2_GPIO_Port, YEL2_Pin);
}

void toggleGreenLeds(void) {
    HAL_GPIO_TogglePin(GRE1_GPIO_Port, GRE1_Pin);
    HAL_GPIO_TogglePin(GRE2_GPIO_Port, GRE2_Pin);
}

void setAllTrafficLeds(int state) {
    HAL_GPIO_WritePin(GPIOA, RED1_Pin | YEL1_Pin | GRE1_Pin |
                             RED2_Pin | YEL2_Pin | GRE2_Pin,
                             state ? TRAFFIC_LED_ON : TRAFFIC_LED_OFF);
}
void toggleAllTrafficLeds(void) {
    HAL_GPIO_TogglePin(GPIOA, RED1_Pin | YEL1_Pin | GRE1_Pin |
                              RED2_Pin | YEL2_Pin | GRE2_Pin);
}
