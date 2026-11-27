#include "command_parser.h"
#include <string.h>

extern UART_HandleTypeDef huart2;

uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE];
volatile uint8_t index_buffer = 0;
volatile uint8_t buffer_flag = 0;

uint8_t command_flag = 0;
uint8_t command_data = CMD_NONE;

typedef enum {
    PARSER_WAIT_START,
    PARSER_READ_CMD
} ParserState_t;

static ParserState_t parser_state = PARSER_WAIT_START;
static uint8_t read_index = 0;
static char cmd_str[MAX_CMD_SIZE];
static uint8_t cmd_index = 0;

void command_parser_init(void) {
    index_buffer = 0;
    read_index = 0;
    buffer_flag = 0;
    command_flag = 0;
    command_data = CMD_NONE;
    parser_state = PARSER_WAIT_START;
    cmd_index = 0;
}

void command_parser_fsm(void) {
    while (read_index != index_buffer && command_flag == 0) {
        uint8_t c = buffer[read_index];
        read_index++;
        if (read_index >= MAX_BUFFER_SIZE) {
            read_index = 0;
        }

        // Echo an toàn trong main loop (KHÔNG đặt trong ISR) để thấy rõ ký tự vừa gõ trên Terminal
        HAL_UART_Transmit(&huart2, &c, 1, 50);

        switch (parser_state) {
            case PARSER_WAIT_START:
                if (c == '!') {
                    cmd_index = 0;
                    parser_state = PARSER_READ_CMD;
                }
                break;

            case PARSER_READ_CMD:
                if (c == '!') {
                    // Nếu gặp dấu '!' mới khi chưa đóng '#' -> bắt đầu lại lệnh mới (vd: !RS!RST#)
                    cmd_index = 0;
                } else if (c == '#') {
                    cmd_str[cmd_index] = '\0';
                    if (strcmp(cmd_str, "RST") == 0) {
                        command_flag = 1;
                        command_data = CMD_RST;
                    } else if (strcmp(cmd_str, "OK") == 0) {
                        command_flag = 1;
                        command_data = CMD_OK;
                    }
                    parser_state = PARSER_WAIT_START;
                } else {
                    if (cmd_index < (MAX_CMD_SIZE - 1)) {
                        cmd_str[cmd_index++] = (char)c;
                    } else {
                        // Chuỗi quá dài bất thường -> hủy và chờ '!' mới
                        parser_state = PARSER_WAIT_START;
                    }
                }
                break;

            default:
                parser_state = PARSER_WAIT_START;
                break;
        }
    }

    // Nếu trong buffer vẫn còn byte chưa xử lý (vd: dán liền "!RST#!OK#"), bật lại cờ cho vòng lặp kế
    if (read_index != index_buffer) {
        buffer_flag = 1;
    }
}
