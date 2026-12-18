/* Screen fullscreen pulse overlay helpers (0x001BAAA8 - 0x001BAB58). */
#include "common.h"
#include "ui/ui_w28_j.h"

void ui_w28_j_draw_pulse_yellow(s32 enabled) {
    s32 alpha;

    if (enabled != 0) {
        alpha = (s16)(player_status_timer_b[0] % 0x80);
        if (alpha >= 0x41) {
            alpha = 0x80 - alpha;
        }
        Sprite_DrawFullscreenQuad(0xA0, 0xA0, 0, alpha);
    }
}

void ui_w28_j_draw_pulse_magenta(s32 enabled) {
    s32 alpha;

    if (enabled != 0) {
        alpha = (s16)(player_status_timer_d[0] % 0x80);
        if (alpha >= 0x41) {
            alpha = 0x80 - alpha;
        }
        Sprite_DrawFullscreenQuad(0xA0, 0, 0xA0, alpha);
    }
}
