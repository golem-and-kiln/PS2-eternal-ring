/* Orb emitter state machines and particle spawners. */
#ifndef ER_EFFECT_EFFECT_EMIT_F_H
#define ER_EFFECT_EFFECT_EMIT_F_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} EffectEmitFVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectEmitFParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectEmitFParticleExtra;

typedef struct {
    u16 active;        /* 0x00 */
    u16 pad_02;        /* 0x02 */
    s32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    u8 pad_1C[0x34];   /* 0x1C */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    s32 damage;        /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[0x27];   /* 0x79 */
} __attribute__((aligned(8))) EffectEmitFSpell;

typedef void (*EffectEmitFStateFunc)(EffectEmitFSpell *spell);

extern EffectEmitFParticleParams effect_particle_params;
extern EffectEmitFParticleExtra effect_particle_extra;
extern EffectEmitFStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern EffectEmitFStateFunc effect_orb_a_state_funcs[];
extern EffectEmitFStateFunc effect_ring_aura_state_funcs[];
extern EffectEmitFStateFunc effect_orb_d_state_funcs[];
extern const EffectEmitFVec4 effect_scale_one_vec4;
extern const EffectEmitFVec4 effect_color_128_vec4;
extern const EffectEmitFVec4 player_burst_spark_color_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void item_w44_c_copy_block64(void *src, void *dst);
extern s32 effect_check_spell_hit(EffectEmitFSpell *spell, s32 param, f32 scale);
extern void effect_w45_a_offset_pos_by_rot(EffectEmitFSpell *spell, f32 radius);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(EffectEmitFSpell *spell);
extern void effect_w29_b_set_spell_faction(EffectEmitFSpell *spell, s32 param);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void effect_emit_f_orb_a_update(EffectEmitFSpell *spell);
void effect_emit_f_orb_a_fly(EffectEmitFSpell *spell);
void effect_emit_f_orb_a_burst(EffectEmitFSpell *spell);
void effect_emit_f_orb_b_init(EffectEmitFSpell *spell);
void effect_emit_f_orb_c_init(EffectEmitFSpell *spell);
void effect_emit_f_orb_c_update(EffectEmitFSpell *spell);
void effect_emit_f_orb_d_init(EffectEmitFSpell *spell);
void effect_emit_f_orb_d_update(EffectEmitFSpell *spell);
void effect_emit_f_orb_d_setup(EffectEmitFSpell *spell);

#endif
