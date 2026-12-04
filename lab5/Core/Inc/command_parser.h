/*
 * command_parser.h
 *
 *  FSM 1: Extracts !RST# and !OK# commands from the UART RX ring buffer
 *  and enqueues them into the command FIFO queue.
 */

#ifndef INC_COMMAND_PARSER_H_
#define INC_COMMAND_PARSER_H_

void command_parser_init(void);
void command_parser_fsm(void);

#endif /* INC_COMMAND_PARSER_H_ */
