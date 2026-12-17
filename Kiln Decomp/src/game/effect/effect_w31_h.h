/* Spark emitter, beam emitter, and floor spell lifecycle helpers. */
#ifndef ER_EFFECT_EFFECT_W31_H_H
#define ER_EFFECT_EFFECT_W31_H_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} EffectW31HVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectW31HParticleParams;

typedef struct {
    u16 active; /* 0x00 */
} EffectW31HParticle;

typedef union {
    s32 life;
    EffectW31HParticle *particle;
} EffectW31HSpellState;

typedef struct {
    u16 active;                 /* 0x00 */
    u16 spell_id;               /* 0x02 */
    s32 timer;                  /* 0x04 */
    void *owner;                /* 0x08 */
    u32 flags;                  /* 0x0C */
    s32 max_timer;              /* 0x10 */
    s32 sub_timer;              /* 0x14 */
    EffectW31HSpellState state; /* 0x18 */
    u8 pad_1C[0x34];            /* 0x1C */
    f32 pos[4];                 /* 0x50 */
    f32 rot[4];                 /* 0x60 */
    s32 kind;                   /* 0x70 */
    void *meta;                 /* 0x74 */
    s8 active_flag;             /* 0x78 */
    u8 pad_79[0x27];            /* 0x79 */
} __attribute__((aligned(8))) EffectW31HSpell;

extern EffectW31HParticleParams effect_particle_params;
extern const EffectW31HVec4 effect_scale_one_vec4;
extern const EffectW31HVec4 effect_color_127_128_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void item_w44_c_copy_block64(void *src, void *dst);
extern void effect_w45_a_offset_pos_by_rot(EffectW31HSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(EffectW31HSpell *spell);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);

void effect_w31_h_spark_emitter_init(EffectW31HSpell *spell);
void effect_w31_h_beam_emitter_init(EffectW31HSpell *spell);
void effect_w31_h_beam_emitter_update(EffectW31HSpell *spell);
void effect_w31_h_clear_active_flag(EffectW31HSpell *spell);
void effect_w31_h_noop(EffectW31HSpell *spell);
void effect_w31_h_floor_spell_init(EffectW31HSpell *spell);

#endif
