/*
 * uart_communication.h
 *
 *  FSM 2: Handles ADC sampling on !RST#, formatting !ADC=xxxx#\r\n,
 *  3-second ARQ retransmission of cached packet, and termination on !OK#.
 */

#ifndef INC_UART_COMMUNICATION_H_
#define INC_UART_COMMUNICATION_H_

#include "main.h"

void uart_communication_init(UART_HandleTypeDef *huart, ADC_HandleTypeDef *hadc);
void uart_communication_fsm(void);

#endif /* INC_UART_COMMUNICATION_H_ */
