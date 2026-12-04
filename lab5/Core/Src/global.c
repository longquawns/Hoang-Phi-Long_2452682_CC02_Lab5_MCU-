/*
 * global.c
 */

#include "global.h"

uint8_t rx_byte = 0U;

volatile uint8_t buffer[MAX_BUFFER_SIZE] = {0};
volatile uint8_t index_buffer = 0U;
volatile uint8_t read_index = 0U;
volatile uint8_t buffer_flag = 0U;
volatile uint32_t rx_overflow_count = 0U;

volatile uint8_t uart_rx_rearm_needed = 0U;
volatile uint32_t uart_error_count = 0U;
volatile uint32_t uart_last_error = 0U;

uint32_t ADC_value = 0U;
HAL_StatusTypeDef adc_cal_status = HAL_OK;

static CommandType_t cmd_queue[CMD_QUEUE_SIZE];
static uint8_t cmd_q_head = 0U;
static uint8_t cmd_q_tail = 0U;

uint8_t rx_buffer_has_data(void)
{
    return (index_buffer != read_index) ? 1U : 0U;
}

void command_queue_init(void)
{
    cmd_q_head = 0U;
    cmd_q_tail = 0U;
}

uint8_t command_queue_is_empty(void)
{
    return (cmd_q_head == cmd_q_tail) ? 1U : 0U;
}

uint8_t command_queue_is_full(void)
{
    uint8_t next_head = (uint8_t)((cmd_q_head + 1U) % CMD_QUEUE_SIZE);
    return (next_head == cmd_q_tail) ? 1U : 0U;
}

uint8_t command_queue_push(CommandType_t cmd)
{
    uint8_t next_head = (uint8_t)((cmd_q_head + 1U) % CMD_QUEUE_SIZE);
    if (next_head == cmd_q_tail)
    {
        return 0U;
    }
    cmd_queue[cmd_q_head] = cmd;
    cmd_q_head = next_head;
    return 1U;
}

uint8_t command_queue_pop(CommandType_t *cmd)
{
    if (cmd == NULL || cmd_q_head == cmd_q_tail)
    {
        return 0U;
    }
    *cmd = cmd_queue[cmd_q_tail];
    cmd_q_tail = (uint8_t)((cmd_q_tail + 1U) % CMD_QUEUE_SIZE);
    return 1U;
}
