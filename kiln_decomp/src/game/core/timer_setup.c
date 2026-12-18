/* EE timer initialization wrapper. */
#include "core/timer.h"
#include "eeregs.h"
#include <eekernel.h>

int Timer_Setup(u32 timer, int mode, int compare, void *handler) {
    if (timer >= 4) {
        return -1;
    }
    /* Step by 0x800 int slots (0x2000 bytes), targeting timer 0 in practice. */
    T0_MODE[timer * 0x800] = mode;
    T0_MODE[timer * 0x800 + 4] = compare;
    if (timer < 2) {
        AddIntcHandler(timer + 9, handler, -1);
        EnableIntc(timer + 9);
    }
    return 0;
}
