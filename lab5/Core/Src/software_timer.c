/*
 * software_timer.c
 */

#include "software_timer.h"
#include "global.h"

typedef struct {
    uint32_t start_tick;
    uint32_t duration_ms;
    uint8_t active;
} SoftTimer_t;

static SoftTimer_t timers[MAX_TIMERS];

void software_timer_init(void)
{
    for (uint8_t i = 0U; i < MAX_TIMERS; i++)
    {
        timers[i].start_tick = 0U;
        timers[i].duration_ms = 0U;
        timers[i].active = 0U;
    }
}

void setTimer(uint8_t index, uint32_t duration_ms)
{
    if (index >= MAX_TIMERS)
    {
        return;
    }
    timers[index].start_tick = HAL_GetTick();
    timers[index].duration_ms = duration_ms;
    timers[index].active = 1U;
}

void stopTimer(uint8_t index)
{
    if (index >= MAX_TIMERS)
    {
        return;
    }
    timers[index].active = 0U;
}

uint8_t isTimerExpired(uint8_t index)
{
    if (index >= MAX_TIMERS || timers[index].active == 0U)
    {
        return 0U;
    }
    if ((uint32_t)(HAL_GetTick() - timers[index].start_tick) >= timers[index].duration_ms)
    {
        timers[index].active = 0U;
        return 1U;
    }
    return 0U;
}
