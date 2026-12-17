/* HUD digit UV lookup helper. */
#include "common.h"
#include "item/item_act_f.h"

void item_act_f_set_digit_uv(f32 *tex_uv, u8 digit_char) {
    s32 digit;
    f32 u_start;

    digit = digit_char - '0';
    u_start = (f32)digit;
    if ((u8)digit < 8U) {
        tex_uv[1] = 0.0f;
        tex_uv[3] = 0.375f;
    }
    if ((u8)(digit_char - '8') < 2U) {
        tex_uv[1] = 0.5f;
        tex_uv[3] = 0.875f;
    }
    tex_uv[0] = u_start * 0.125f;
    tex_uv[2] = tex_uv[0] + 0.125f;
}
