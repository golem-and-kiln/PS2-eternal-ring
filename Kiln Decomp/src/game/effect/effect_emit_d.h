/* Effect emitters for spell initialization, beam update, and arc setup. */
#ifndef ER_EFFECT_EFFECT_EMIT_D_H
#define ER_EFFECT_EFFECT_EMIT_D_H

#include "common.h"

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectEmitDParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectEmitDParticleExtra;

typedef struct {
    u8 pad_00[0x5A]; /* 0x00 */
    u8 flags;        /* 0x5A */
} EffectEmitDOwner;

typedef struct {
    u16 active;              /* 0x00 */
    u16 pad_02;              /* 0x02 */
    u32 timer;               /* 0x04 */
    EffectEmitDOwner *owner; /* 0x08 */
    s32 flags;               /* 0x0C */
    s32 max_timer;           /* 0x10 */
    s32 sub_timer;           /* 0x14 */
    s32 state;               /* 0x18 */
    u8 pad_1C[0x24];         /* 0x1C */
    f32 radius_scale;        /* 0x40 */
    u8 pad_44[0x0C];         /* 0x44 */
    f32 pos[4];              /* 0x50 */
    f32 rot[4];              /* 0x60 */
    s32 kind;                /* 0x70 */
    u8 *meta;                /* 0x74 */
    s8 active_flag;          /* 0x78 */
    u8 pad_79[0x27];         /* 0x79 */
} __attribute__((aligned(8))) EffectEmitDSpell;

extern f32 game_camera[];
extern EffectEmitDParticleParams effect_particle_params;
extern EffectEmitDParticleExtra effect_particle_extra;
extern u8 *spell_def_table;

extern void item_w44_c_copy_block64(void *src, void *dst);
extern void effect_w29_b_set_spell_faction(EffectEmitDSpell *spell, s32 param);
extern EffectEmitDSpell *effect_w29_b_spawn_spell(s32 effect_id, f32 *pos, f32 *rot, s32 param_a, s32 param_b);

void effect_emit_d_spell_a_init(EffectEmitDSpell *spell);
void effect_emit_d_spell_b_init(EffectEmitDSpell *spell);
void effect_emit_d_spell_c_init(EffectEmitDSpell *spell);
void effect_emit_d_burst_init(EffectEmitDSpell *spell);
void effect_emit_d_beam_init(EffectEmitDSpell *spell);
void effect_emit_d_beam_update(EffectEmitDSpell *spell);
void effect_emit_d_arc_init(EffectEmitDSpell *spell);
void effect_emit_d_delay_init(EffectEmitDSpell *spell);

#endif
