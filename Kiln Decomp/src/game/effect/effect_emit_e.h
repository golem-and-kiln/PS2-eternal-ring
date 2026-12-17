/* Orb, blast, beam, and target-orb emitter effect helpers. */
#ifndef ER_EFFECT_EFFECT_EMIT_E_H
#define ER_EFFECT_EFFECT_EMIT_E_H

#include "common.h"
#include "core/game.h"

typedef struct {
    u8 pad_00[0x2C];  /* 0x00 */
    f32 *target_pos;  /* 0x2C */
    u8 pad_30[0x2A];  /* 0x30 */
    u8 flags;         /* 0x5A */
} EffectEmitEOwner;

typedef struct {
    u16 active;                    /* 0x00 */
    u16 pad_02;                    /* 0x02 */
    u32 timer;                     /* 0x04 */
    EffectEmitEOwner *owner;       /* 0x08 */
    u32 flags;                     /* 0x0C */
    s32 max_timer;                 /* 0x10 */
    s32 sub_timer;                 /* 0x14 */
    s32 state;                     /* 0x18 */
    s32 phase_timer;               /* 0x1C */
    ActiveActorSlot *target_actor; /* 0x20 */
    u8 pad_24[0x2C];               /* 0x24 */
    f32 pos[4];                    /* 0x50 */
    f32 rot[4];                    /* 0x60 */
    s32 kind;                      /* 0x70 */
    s32 damage;                    /* 0x74 */
    s8 active_flag;                /* 0x78 */
    u8 pad_79[2];                  /* 0x79 */
    s8 se_slot;                    /* 0x7B */
    u8 pad_7C[0x24];               /* 0x7C */
} __attribute__((aligned(8))) EffectEmitESpell;

typedef void (*EffectEmitEStateFunc)(EffectEmitESpell *spell);

extern EffectEmitEStateFunc effect_target_orb_pillar_funcs[];

extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern void effect_w45_a_offset_pos_by_rot(EffectEmitESpell *spell, f32 radius);

void effect_emit_e_orb_cleanup_a(EffectEmitESpell *spell);
void effect_emit_e_orb_noop_a(void);
void effect_emit_e_orb_cleanup_b(EffectEmitESpell *spell);
void effect_emit_e_orb_noop_b(void);
void effect_emit_e_blast_init(EffectEmitESpell *spell);
void effect_emit_e_beam_init(EffectEmitESpell *spell);
void effect_emit_e_target_orb_init(EffectEmitESpell *spell);
void effect_emit_e_target_orb_update(EffectEmitESpell *spell);

#endif
