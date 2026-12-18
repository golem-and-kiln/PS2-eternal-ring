/* Debug vector printing and input clear helpers. */
#ifndef ER_CORE_DEBUG_PRINT_H
#define ER_CORE_DEBUG_PRINT_H

#include "common.h"

extern s32 pad_enabled;

void Debug_ClearPadFlag(void);
void Debug_PrintVector4(f32 *coords);

#endif
