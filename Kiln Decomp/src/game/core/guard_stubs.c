/* Reserved-stack guard check stubs. */
#include "core/guard_stubs.h"

s32 System_GuardCheckStubA(s32 guard_flag, char *target) {
    volatile u8 reserved[0x80];

    (void)guard_flag;
    (void)target;
    (void)reserved;
    return 1;
}

s32 System_GuardCheckStubB(void) {
    volatile u8 reserved[0x80];

    (void)reserved;
    return 1;
}
