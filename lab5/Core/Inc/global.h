/*
 * global.h
 *
 *  Shared constants, data types, RX ring buffer indices, and command FIFO queue
 *  for STM32 Lab 5 UART Communication & ARQ.
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include <stdint.h>

/* Ring buffer size: 1 slot reserved to distinguish FULL vs EMPTY (capacity = 29 bytes) */
#define MAX_BUFFER_SIZE     30U
#define MAX_CMD_LEN         10U

/* FIFO command queue size: 1 slot reserved (capacity = 7 pending commands) */
#define CMD_QUEUE_SIZE      8U

/* LED pin alias matching MX_GPIO_Init() in main.c (PA5) */
#define LED_GPIO_Port       GPIOA
#define LED_Pin             GPIO_PIN_5

/* Software timer indices and durations */
#define TIMER_COMM_TIMEOUT  0U
#define TIMER_LED_BLINK     1U
#define MAX_TIMERS          2U

#define COMM_TIMEOUT_MS     3000U
#define LED_BLINK_MS        500U

typedef enum {
    CMD_NONE = 0,
    CMD_RST,
    CMD_OK
} CommandType_t;

/* Temporary single-byte target for HAL_UART_Receive_IT (non-volatile to avoid HAL cast warning) */
extern uint8_t rx_byte;

/* SPSC RX Ring Buffer shared between UART RX ISR (producer) and command_parser_fsm (consumer) */
extern volatile uint8_t buffer[MAX_BUFFER_SIZE];
extern volatile uint8_t index_buffer;        /* head: written only by ISR */
extern volatile uint8_t read_index;          /* tail: written only by parser, read by ISR */
extern volatile uint8_t buffer_flag;         /* set by ISR when a new byte is stored */
extern volatile uint32_t rx_overflow_count;  /* count of dropped bytes when RX buffer is full */

/* UART ISR recovery & error diagnostics */
extern volatile uint8_t uart_rx_rearm_needed;
extern volatile uint32_t uart_error_count;
extern volatile uint32_t uart_last_error;

/* Latest sampled ADC value cached for ARQ retransmission */
extern uint32_t ADC_value;

/* ADC calibration result recorded at startup */
extern HAL_StatusTypeDef adc_cal_status;

/* RX ring buffer helper */
uint8_t rx_buffer_has_data(void);

/* Small FIFO command queue between command_parser_fsm and uart_communication_fsm */
void command_queue_init(void);
uint8_t command_queue_is_empty(void);
uint8_t command_queue_is_full(void);
uint8_t command_queue_push(CommandType_t cmd);
uint8_t command_queue_pop(CommandType_t *cmd);

#endif /* INC_GLOBAL_H_ */
