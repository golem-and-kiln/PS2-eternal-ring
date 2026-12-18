/* Debug guard printf helper. */
#include "common.h"
#include "core/game_sys.h"

s32 stage_debug_guard_log(s32 code, s32 result_val) {
    if (System_GuardCheckStubA() != 0) {
        printf((const char *)stage_debug_guard_str_line_fmt, code);
        printf("%s", (const char *)str_cannot_read_array_file);
    }
    return result_val;
}
