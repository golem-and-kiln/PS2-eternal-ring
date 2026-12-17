/* Stage loop no-op stubs and stage hook wrapper. */
#include "common.h"
#include "core/game_loop_c.h"

void game_loop_c_noop_a(void) {
}

void game_loop_c_noop_b(void) {
}

void game_loop_c_call_stage_hook(void) {
    u8 unused[0x110];

    (void)unused;
    gfx_backup_framebuffer_vram();
}

void game_loop_c_noop_c(void) {
}
