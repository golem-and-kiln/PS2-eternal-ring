/* Map sky-barrage spell charge state handler (0x00194E40 - 0x00194F57). */
#ifndef ER_PLAYER_PLAYER_W37_I_H
#define ER_PLAYER_PLAYER_W37_I_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} PlayerW37IVec4;

typedef struct {
    u8 pad_00[0x04];   /* 0x00 */
    u32 timer;         /* 0x04 */
    u8 pad_08[0x10];   /* 0x08 */
    s32 state;         /* 0x18 */
    u8 pad_1C[0x20];   /* 0x1C */
    f32 param_a;       /* 0x3C */
    u8 pad_40[0x10];   /* 0x40 */
    f32 pos[4];        /* 0x50 */
    u8 pad_60[0x18];   /* 0x60 */
    s8 done_flag;      /* 0x78 */
    u8 pad_79[0x02];   /* 0x79 */
    s8 se_slot;        /* 0x7B */
} __attribute__((aligned(8))) PlayerW37ISpell;

extern const PlayerW37IVec4 effect_color_128_vec4;
extern const PlayerW37IVec4 ring_pillar_scale_eight_vec4;
extern const PlayerW37IVec4 player_sky_charge_init_vec4;

extern void Vector_Copy(f32 *dst, f32 *src);
extern s32 sound_play_se_3d_loop_at(s32 param0, s32 param1, s32 param2, f32 param3, f32 param4, f32 param5, f32 param6);
extern void ring_pillar_vfx_emit_sky_beam(f32 *pos, u32 timer, f32 scale);

void player_w37_i_sky_charge(PlayerW37ISpell *spell);

#endif
