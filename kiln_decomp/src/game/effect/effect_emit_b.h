/* Spell emitter effect behaviors: ring, trail, orb, and ground-aligned initializers and dispatchers. */
#ifndef ER_EFFECT_EFFECT_EMIT_B_H
#define ER_EFFECT_EFFECT_EMIT_B_H

#include "common.h"

typedef struct {
    u16 active;         /* 0x00 */
    u16 pad_02;         /* 0x02 */
    u32 timer;          /* 0x04 */
    void *owner;        /* 0x08 */
    u32 flags;          /* 0x0C */
    s32 max_timer;      /* 0x10 */
    s32 sub_timer;      /* 0x14 */
    s32 state;          /* 0x18 */
    u8 pad_1C[0x24];    /* 0x1C */
    f32 radius_scale;   /* 0x40 */
    u8 pad_44[0x0C];    /* 0x44 */
    f32 pos[4];         /* 0x50 */
    f32 rot[4];         /* 0x60 */
    u8 pad_70[0x08];    /* 0x70 */
    s8 active_flag;     /* 0x78 */
    u8 pad_79[0x27];    /* 0x79 */
} __attribute__((aligned(8))) EffectEmitBSpell;

typedef void (*EffectEmitBStateFunc)(EffectEmitBSpell *spell);

extern EffectEmitBStateFunc effect_delayed_chain_state_funcs[];
extern EffectEmitBStateFunc effect_trail_state_funcs[];
extern EffectEmitBStateFunc effect_bind_orb_proj_funcs[];

extern void effect_w45_a_offset_pos_by_rot(EffectEmitBSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(EffectEmitBSpell *spell);
extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);

void effect_emit_b_ring_init(EffectEmitBSpell *spell);
void effect_emit_b_ring_update(EffectEmitBSpell *spell);
void effect_emit_b_trail_init(EffectEmitBSpell *spell);
void effect_emit_b_trail_update(EffectEmitBSpell *spell);
void effect_emit_b_orb_init(EffectEmitBSpell *spell);
void effect_emit_b_orb_update(EffectEmitBSpell *spell);
void effect_emit_b_ground_init(EffectEmitBSpell *spell);

#endif
