#include "uart_communication.h"
#include "command_parser.h"
#include "software_timer.h"
#include <stdio.h>
#include <string.h>

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

typedef enum {
    UART_IDLE,
    UART_WAIT_OK
} UartCommState_t;

static UartCommState_t comm_state = UART_IDLE;
static uint32_t adc_value = 0;
static char tx_buffer[32];

void uart_communication_init(void) {
    comm_state = UART_IDLE;
    adc_value = 0;
    memset(tx_buffer, 0, sizeof(tx_buffer));
}

void uart_communication_fsm(void) {
    switch (comm_state) {
        case UART_IDLE:
            if (command_flag == 1) {
                command_flag = 0;
                if (command_data == CMD_RST) {
                    adc_value = HAL_ADC_GetValue(&hadc1);
                    // Lưu vào tx_buffer (cache) để dùng lại nếu phải retransmit
                    // Có thể bỏ "\r\n" nếu chỉ muốn in thuần "!ADC=xxxx#"
                    int len = sprintf(tx_buffer, "\r\n!ADC=%lu#\r\n", (unsigned long)adc_value);
                    HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, (uint16_t)len, 1000);
                    setTimer1(3000); // Bật bộ đếm timeout 3 giây chờ !OK#
                    comm_state = UART_WAIT_OK;
                }
            }
            break;

        case UART_WAIT_OK:
            if (command_flag == 1) {
                command_flag = 0;
                if (command_data == CMD_OK) {
                    comm_state = UART_IDLE;
                } else if (command_data == CMD_RST) {
                    // Nếu đang chờ !OK# mà người dùng gửi !RST# mới -> đọc ADC mới & reset timer 3s
                    adc_value = HAL_ADC_GetValue(&hadc1);
                    int len = sprintf(tx_buffer, "\r\n!ADC=%lu#\r\n", (unsigned long)adc_value);
                    HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, (uint16_t)len, 1000);
                    setTimer1(3000);
                }
            }

            if (comm_state == UART_WAIT_OK && timer1_flag == 1) {
                // Quá 3 giây chưa nhận !OK# -> gửi lại ĐÚNG gói tin cũ (không đọc lại ADC)
                HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, (uint16_t)strlen(tx_buffer), 1000);
                setTimer1(3000);
            }
            break;

        default:
            comm_state = UART_IDLE;
            break;
    }
}
