/* EE timer setup and EE timer 0 tick counter. */
#ifndef ER_CORE_TIMER_H
#define ER_CORE_TIMER_H

#include "common.h"

/* Programs EE timer `timer` with `mode` and `compare`; timers 0 and 1 register `handler` on INTC. */
int Timer_Setup(u32 timer, int mode, int compare, void *handler);

/* Timer 0 overflow interrupt handler: increments timer_overflow_count and clears EQUF. */
void Timer_CountOverflow(void);

/* Resets the timer 0 overflow count and hardware counter register. */
void Timer_Restart(void);

/* Returns elapsed timer 0 ticks since Timer_Restart (60000 ticks per overflow). */
int Timer_GetTicks(void);

extern int timer_overflow_count;

#endif
