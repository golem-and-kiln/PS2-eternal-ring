/* Ring spell aura crescent, slash spark, ground sigil, ring burst, and spin ring effects. */
#ifndef ER_RING_RING_AURA_FX_H
#define ER_RING_RING_AURA_FX_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingAuraFxVec4;

typedef union {
    u32 raw;
    struct {
        u32 pad_0 : 20;
        u32 attr_flag_bit4 : 1;
        u32 pad_21 : 11;
    } bits;
} RingAuraFxParticleCtrl;

typedef struct {
    s32 life;                    /* 0x00 */
    s32 fade;                    /* 0x04 */
    s32 param_08;                /* 0x08 */
    s32 param_0C;                /* 0x0C */
    s32 param_10;                /* 0x10 */
    s32 param_14;                /* 0x14 */
    s32 param_18;                /* 0x18 */
    RingAuraFxParticleCtrl ctrl; /* 0x1C */
} RingAuraFxParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingAuraFxParticleExtra;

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
} __attribute__((aligned(8))) RingAuraFxSpell;

extern f32 sin_cos_table[];
extern RingAuraFxParticleParams effect_particle_params;
extern RingAuraFxParticleExtra effect_particle_extra;
extern const RingAuraFxVec4 effect_scale_one_vec4;
extern const RingAuraFxVec4 effect_color_128_vec4;
extern const RingAuraFxVec4 player_burst_flash_scale_vec4;
extern const RingAuraFxVec4 ring_pillar_scale_one_half_vec4;
extern const RingAuraFxVec4 ring_aura_half_pi_rot_vec4;
extern const RingAuraFxVec4 ring_aura_scale_point_eight_vec4;
extern const f64 ring_aura_jitter_span_dp;
extern const f64 ring_aura_jitter_base_dp;

extern void Vector_Copy(void *dst, void *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 ring_cast_c_snap_pos_to_ground(f32 *pos);

void ring_aura_fx_emit_crescent_pair(RingAuraFxSpell *spell);
void ring_aura_fx_spawn_slash_sparks(RingAuraFxSpell *spell);
void ring_aura_fx_spawn_ground_sigil(RingAuraFxSpell *spell);
void ring_aura_fx_spawn_snapped_sigil(RingAuraFxSpell *spell);
void ring_aura_fx_spawn_ring_burst(RingAuraFxSpell *spell);
void ring_aura_fx_emit_counter_spin_rings(RingAuraFxSpell *spell);

#endif
