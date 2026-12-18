/* Ring aura and halo orb spell types and handler prototypes. */
#ifndef ER_EFFECT_EFFECT_RING_AURA_SPELLS_H
#define ER_EFFECT_EFFECT_RING_AURA_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectRingAuraVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    union {
        u32 raw;
        u8 bytes[4];
    } ctrl;       /* 0x1C */
} EffectRingAuraParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectRingAuraParticleExtra;

typedef struct {
    s32 type_a;
    u32 period;
    f32 scale_mult;
} EffectHaloRingLayer;

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x34]; /* 0x1C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectRingAuraSpell;

typedef void (*EffectRingAuraStateFunc)(EffectRingAuraSpell *spell);

extern EffectRingAuraParticleParams effect_particle_params;
extern EffectRingAuraParticleExtra effect_particle_extra;
extern const EffectRingAuraVec4 effect_scale_one_vec4;
extern const EffectRingAuraVec4 effect_color_128_vec4;
extern EffectRingAuraStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern u32 game_frame_counter;

extern void Vector_Copy(void *dst, void *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(EffectRingAuraSpell *spell, s32 param, f32 scale);
extern void menu_spell_clear_extra(EffectRingAuraSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void effect_ring_aura_spell_init(EffectRingAuraSpell *spell);
void effect_ring_aura_fly_update(EffectRingAuraSpell *spell);
void effect_ring_aura_burst_update(EffectRingAuraSpell *spell);
void effect_halo_orb_fly_update(EffectRingAuraSpell *spell);
void effect_halo_orb_burst_update(EffectRingAuraSpell *spell);

#endif
