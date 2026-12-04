/*
 * command_parser.c
 */

#include "command_parser.h"
#include "global.h"
#include <string.h>

typedef enum {
    PARSER_WAIT_START = 0,
    PARSER_COLLECT
} ParserState_t;

static ParserState_t parser_state = PARSER_WAIT_START;
static char cmd_buf[MAX_CMD_LEN];
static uint8_t cmd_len = 0U;

void command_parser_init(void)
{
    parser_state = PARSER_WAIT_START;
    cmd_len = 0U;
    cmd_buf[0] = '\0';
    read_index = 0U;
}

void command_parser_fsm(void)
{
    while (read_index != index_buffer)
    {
        /* Pause consuming RX bytes if command FIFO queue is full to prevent command loss */
        if (command_queue_is_full())
        {
            break;
        }

        /* Read byte BEFORE advancing volatile read_index (SPSC ordering) */
        uint8_t ch = buffer[read_index];
        read_index = (uint8_t)((read_index + 1U) % MAX_BUFFER_SIZE);

        switch (parser_state)
        {
            case PARSER_WAIT_START:
                if (ch == '!')
                {
                    cmd_len = 0U;
                    parser_state = PARSER_COLLECT;
                }
                break;

            case PARSER_COLLECT:
                if (ch == '!')
                {
                    /* Restart frame capture from the newest '!' (handles e.g. !RS!RST#) */
                    cmd_len = 0U;
                }
                else if (ch == '#')
                {
                    cmd_buf[cmd_len] = '\0';
                    if (strcmp(cmd_buf, "RST") == 0)
                    {
                        (void)command_queue_push(CMD_RST);
                    }
                    else if (strcmp(cmd_buf, "OK") == 0)
                    {
                        (void)command_queue_push(CMD_OK);
                    }
                    cmd_len = 0U;
                    parser_state = PARSER_WAIT_START;
                }
                else
                {
                    if (cmd_len < (MAX_CMD_LEN - 1U))
                    {
                        cmd_buf[cmd_len++] = (char)ch;
                    }
                    else
                    {
                        /* Command payload too long: discard frame and wait for next '!' */
                        cmd_len = 0U;
                        parser_state = PARSER_WAIT_START;
                    }
                }
                break;

            default:
                cmd_len = 0U;
                parser_state = PARSER_WAIT_START;
                break;
        }
    }
}
