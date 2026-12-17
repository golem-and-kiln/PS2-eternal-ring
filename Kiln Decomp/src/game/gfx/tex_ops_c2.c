/* Model part direction angle calculation. */
#include "common.h"
#include "gfx/tex_ops_c.h"
#include <stdint.h>

void tex_ops_c_calc_part_angles(TexOpsCModelInstance *model, s32 part_id, f32 *out_angles) {
    s8 unused_buf[0x40];
    f32 vec_out[4];
    f32 vec_in[4];
    s32 part_offset;
    f32 pitch;

    (void)unused_buf;
    memset(vec_in, 0, sizeof(vec_in));
    vec_in[2] = 1000000.0f;
    part_offset = gfx_find_anim_part_index((s32)(uintptr_t)model, part_id) * 0xA0;
    Vu0_ApplyMatrixNoTranslate(vec_out, (u8 *)model->part_nodes + part_offset, vec_in);
    pitch = atan2f(vec_out[1], sqrtf(vec_out[0] * vec_out[0] + vec_out[2] * vec_out[2]));
    out_angles[0] = ((pitch + 3.1415927410125732f) - (f32)(s32)((pitch + 3.1415927410125732f) / 6.2831854820251465f) * 6.2831854820251465f) - 3.1415927410125732f;
    Vu0_ApplyMatrixNoTranslate(vec_out, (u8 *)model->part_nodes + part_offset, vec_in);
    out_angles[1] = atan2f(vec_out[0], vec_out[2]);
    out_angles[3] = 1.0f;
    out_angles[2] = 0.0f;
}
