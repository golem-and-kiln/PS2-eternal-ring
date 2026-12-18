/* Ring spell pulse scale vector calculation (part 5: 0x001B9DB0). */
#include "common.h"
#include "ui/ui_menu.h"

void ui_menu_effect_calc_pulse_scale(UiMenuSpell *spell, f32 *out_scale) {
    f32 scale;

    if (spell->timer < 0x1EU) {
        scale = (f32)spell->timer / 30.0f;
    } else {
        scale = sinf((f32)(game_frame_counter & 0x1F) * 0.03125f * TWO_PI) * 0.05f + 1.0f;
    }
    out_scale[0] = out_scale[1] = out_scale[2] = scale;
}
