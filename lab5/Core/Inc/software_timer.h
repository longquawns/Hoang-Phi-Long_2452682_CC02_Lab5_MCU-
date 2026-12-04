/*
 * software_timer.h
 *
 *  Non-blocking software timers backed by HAL_GetTick() (1 ms SysTick).
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>

void software_timer_init(void);
void setTimer(uint8_t index, uint32_t duration_ms);
void stopTimer(uint8_t index);
uint8_t isTimerExpired(uint8_t index);

#endif /* INC_SOFTWARE_TIMER_H_ */
