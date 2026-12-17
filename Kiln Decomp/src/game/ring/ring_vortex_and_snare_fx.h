/* Vortex core/orbit emitters and ring snare detonation/vortex/shatter VFX helpers. */
#ifndef ER_RING_RING_VORTEX_AND_SNARE_FX_H
#define ER_RING_RING_VORTEX_AND_SNARE_FX_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingVortexSnareVec4;

typedef union {
    u32 raw;
    struct {
        u32 pad_0 : 20;
        u32 attr_flag_bit4 : 1;
        u32 pad_21 : 5;
        u32 ctrl_hi_bit2 : 1;
        u32 ctrl_hi_bit3 : 1;
        u32 pad_28 : 4;
    } bits;
} RingVortexSnareParticleCtrl;

typedef struct {
    s32 life;                         /* 0x00 */
    s32 fade;                         /* 0x04 */
    s32 param_08;                     /* 0x08 */
    s32 param_0C;                     /* 0x0C */
    s32 param_10;                     /* 0x10 */
    s32 param_14;                     /* 0x14 */
    s32 param_18;                     /* 0x18 */
    RingVortexSnareParticleCtrl ctrl; /* 0x1C */
} RingVortexSnareParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingVortexSnareParticleExtra;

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
} __attribute__((aligned(8))) RingVortexSnareSpell;

extern f32 sin_cos_table[];
extern RingVortexSnareParticleParams effect_particle_params;
extern RingVortexSnareParticleExtra effect_particle_extra;
extern const RingVortexSnareVec4 effect_scale_one_vec4;
extern const RingVortexSnareVec4 effect_color_128_vec4;
extern const RingVortexSnareVec4 player_burst_flash_scale_vec4;
extern const RingVortexSnareVec4 ring_aura_half_pi_rot_vec4;

extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void map_vortex_emit_core_glow(RingVortexSnareSpell *spell, f32 pos_y, f32 scale_y, f32 color_scale);
void map_vortex_emit_orbit_sparks(RingVortexSnareSpell *spell);
void ring_snare_spawn_detonate_fx(RingVortexSnareSpell *spell);
void ring_snare_spawn_vortex_fx(f32 *pos);
void ring_snare_spawn_shatter_fx(f32 *pos);

#endif
