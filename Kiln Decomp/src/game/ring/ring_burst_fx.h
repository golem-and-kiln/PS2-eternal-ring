/* Ring spell charge sparks, radial burst, and twin-wing particle emitters. */
#ifndef ER_RING_RING_BURST_FX_H
#define ER_RING_RING_BURST_FX_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingBurstFxVec4;

typedef struct {
    u32 pad_0 : 20;
    u32 attr_flag_bit4 : 1;
} RingBurstFxParticleFlags;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} RingBurstFxParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingBurstFxParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    s32 phase_timer; /* 0x1C */
    u8 pad_20[0x30]; /* 0x20 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    u8 pad_70[0x30]; /* 0x70 */
} __attribute__((aligned(8))) RingBurstFxSpell;

extern f32 sin_cos_table[];
extern RingBurstFxParticleParams effect_particle_params;
extern RingBurstFxParticleExtra effect_particle_extra;
extern const RingBurstFxVec4 effect_scale_one_vec4;
extern const RingBurstFxVec4 effect_color_128_vec4;
extern const RingBurstFxVec4 player_spell_scale_vec4;
extern const RingBurstFxVec4 player_pillar_scale_two_vec4;
extern const f64 ring_burst_fx_neg_half_pi;

extern void Vector_Copy(void *dst, void *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void ring_burst_fx_spawn_charge_sparks(RingBurstFxSpell *spell);
void ring_burst_fx_spawn_radial_explosion(RingBurstFxSpell *spell);
void ring_burst_fx_spawn_expanding_wings(RingBurstFxSpell *spell, s32 step);
void ring_burst_fx_spawn_eased_wings(RingBurstFxSpell *spell, s32 step);

#endif
