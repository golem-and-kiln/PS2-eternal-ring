/* Debug vector printing and input clear helpers. */
#include "common.h"
#include "core/debug_print.h"
#include <stdio.h>

void Debug_ClearPadFlag(void) {
    pad_enabled = 0;
}

void Debug_PrintVector4(f32 *coords) {
    printf("(%f,%f,%f,%f)\n", coords[0], coords[1], coords[2], coords[3]);
}
