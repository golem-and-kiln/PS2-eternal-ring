/* EE timer 0 counter and overflow tracking. */
#include "core/timer.h"
#include "eeregs.h"

void Timer_CountOverflow(void) {
    timer_overflow_count++;
    *T0_MODE |= TIMER_MODE_EQUF;
}

void Timer_Restart(void) {
    timer_overflow_count = 0;
    *T0_COUNT = 0;
}

int Timer_GetTicks(void) {
    return timer_overflow_count * 60000 + *T0_COUNT;
}
