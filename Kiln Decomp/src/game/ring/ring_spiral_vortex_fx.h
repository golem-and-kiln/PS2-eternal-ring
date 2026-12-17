/* Spiral vortex lightning arc, column ring, core pillar, and detonation flash VFX helpers. */
#ifndef ER_RING_RING_SPIRAL_VORTEX_FX_H
#define ER_RING_RING_SPIRAL_VORTEX_FX_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingSpiralVortexVec4;

typedef union {
    u32 raw;
    struct {
        u32 pad_0 : 18;
        u32 attr_flag_bit2 : 1;
        u32 pad_19 : 1;
        u32 attr_flag_bit4 : 1;
        u32 pad_21 : 11;
    } bits;
} RingSpiralVortexParticleCtrl;

typedef struct {
    s32 life;                          /* 0x00 */
    s32 fade;                          /* 0x04 */
    s32 param_08;                      /* 0x08 */
    s32 param_0C;                      /* 0x0C */
    s32 param_10;                      /* 0x10 */
    s32 param_14;                      /* 0x14 */
    s32 param_18;                      /* 0x18 */
    RingSpiralVortexParticleCtrl ctrl; /* 0x1C */
} RingSpiralVortexParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingSpiralVortexParticleExtra;

typedef struct {
    u16 active;        /* 0x00 */
    u16 pad_02;        /* 0x02 */
    u32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    s32 phase_timer;   /* 0x1C */
    void *target;      /* 0x20 */
    void *active_slot; /* 0x24 */
    u8 pad_28[0x28];   /* 0x28 */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
} __attribute__((aligned(8))) RingSpiralVortexSpell;

typedef struct {
    u32 period;
    f32 divisor;
    s32 reverse_spin;
} RingSpiralVortexRingLayer;

extern f32 sin_cos_table[];
extern RingSpiralVortexParticleParams effect_particle_params;
extern RingSpiralVortexParticleExtra effect_particle_extra;
extern const RingSpiralVortexVec4 effect_color_128_vec4;
extern const RingSpiralVortexVec4 player_pillar_scale_two_vec4;
extern const RingSpiralVortexVec4 effect_color_255_128_vec4;
extern const RingSpiralVortexVec4 player_burst_flash_scale_vec4;
extern const RingSpiralVortexVec4 player_burst_flash_color_vec4;
extern const RingSpiralVortexVec4 ring_vortex_core_scale_vec4;
extern const RingSpiralVortexVec4 ring_vortex_pillar_scale_vec4;

extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern void ring_shield_vfx_emit_beam_arc(f32 *pos, f32 *rot, f32 *end_pos);

void ring_spiral_vortex_emit_lightning_arc(RingSpiralVortexSpell *spell, f32 radius_scale);
void ring_spiral_vortex_emit_outer_column(RingSpiralVortexSpell *spell, f32 scale_factor, f32 color_scale);
void ring_spiral_vortex_emit_stacked_rings(RingSpiralVortexSpell *spell, f32 scale_factor, f32 color_scale);
void ring_spiral_vortex_spawn_core_pillar(RingSpiralVortexSpell *spell);
void ring_spiral_vortex_spawn_detonate_flash(RingSpiralVortexSpell *spell);

#endif
