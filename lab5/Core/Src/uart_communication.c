/*
 * uart_communication.c
 */

#include "uart_communication.h"
#include "global.h"
#include "software_timer.h"
#include <stdio.h>

typedef enum {
    COMM_IDLE = 0,
    COMM_SEND_ADC,
    COMM_WAIT_OK
} CommState_t;

static UART_HandleTypeDef *comm_huart = NULL;
static ADC_HandleTypeDef *comm_hadc = NULL;
static CommState_t comm_state = COMM_IDLE;
static char tx_buf[32];
static uint16_t tx_len = 0U;

void uart_communication_init(UART_HandleTypeDef *huart, ADC_HandleTypeDef *hadc)
{
    comm_huart = huart;
    comm_hadc = hadc;
    comm_state = COMM_IDLE;
    tx_len = 0U;
    tx_buf[0] = '\0';
    stopTimer(TIMER_COMM_TIMEOUT);
}

void uart_communication_fsm(void)
{
    CommandType_t cmd = CMD_NONE;

    if (comm_huart == NULL || comm_hadc == NULL)
    {
        return;
    }

    switch (comm_state)
    {
        case COMM_IDLE:
            if (command_queue_pop(&cmd))
            {
                if (cmd == CMD_RST)
                {
                    comm_state = COMM_SEND_ADC;
                }
                /* Stray CMD_OK in IDLE is discarded */
            }
            break;

        case COMM_SEND_ADC:
        {
            int n;
            /* Sample new ADC value ONLY when entering a fresh !RST# transaction */
            ADC_value = HAL_ADC_GetValue(comm_hadc);
            n = snprintf(tx_buf, sizeof(tx_buf), "!ADC=%lu#\r\n", (unsigned long)ADC_value);
            if (n > 0)
            {
                tx_len = (n < (int)sizeof(tx_buf)) ? (uint16_t)n : (uint16_t)(sizeof(tx_buf) - 1U);
                (void)HAL_UART_Transmit(comm_huart, (uint8_t *)tx_buf, tx_len, 100U);
            }
            else
            {
                tx_len = 0U;
            }
            setTimer(TIMER_COMM_TIMEOUT, COMM_TIMEOUT_MS);
            comm_state = COMM_WAIT_OK;
            break;
        }

        case COMM_WAIT_OK:
            if (command_queue_pop(&cmd))
            {
                if (cmd == CMD_OK)
                {
                    stopTimer(TIMER_COMM_TIMEOUT);
                    comm_state = COMM_IDLE;
                    break;
                }
                /* Repeated CMD_RST while waiting for !OK# is ignored to preserve ARQ session */
            }

            if (isTimerExpired(TIMER_COMM_TIMEOUT))
            {
                /* Retransmit the EXACT cached packet without reading a new ADC value */
                if (tx_len > 0U)
                {
                    (void)HAL_UART_Transmit(comm_huart, (uint8_t *)tx_buf, tx_len, 100U);
                }
                setTimer(TIMER_COMM_TIMEOUT, COMM_TIMEOUT_MS);
            }
            break;

        default:
            stopTimer(TIMER_COMM_TIMEOUT);
            comm_state = COMM_IDLE;
            break;
    }
}
