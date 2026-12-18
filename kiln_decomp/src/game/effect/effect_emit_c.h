/* Orb slot, beam, and glow effect emitters. */
#ifndef ER_EFFECT_EFFECT_EMIT_C_H
#define ER_EFFECT_EFFECT_EMIT_C_H

#include "common.h"
#include "math/vu0.h"

typedef struct {
    f32 pos[4];      /* 0x00 */
    u8 pad_10[0x24]; /* 0x10 */
    u8 active;       /* 0x34 */
    u8 pad_35[0x4B]; /* 0x35 */
} EffectEmitCSlot;

typedef struct {
    u8 pad_00[2];      /* 0x00 */
    u8 active;         /* 0x02 */
    u8 flags;          /* 0x03 */
    u8 pad_04[8];      /* 0x04 */
    u32 timer;         /* 0x0C */
    f32 pos[4];        /* 0x10 */
    f32 rot[4];        /* 0x20 */
    f32 scale[4];      /* 0x30 */
    f32 color[4];      /* 0x40 */
    s32 duration;      /* 0x50 */
    s32 hold_len;      /* 0x54 */
    s32 variant;       /* 0x58 */
    u8 pad_5C[0x14];   /* 0x5C */
    f32 speed;         /* 0x70 */
    f32 vel[3];        /* 0x74 */
    f32 drag;          /* 0x80 */
    f32 color_step[3]; /* 0x84 */
} EffectEmitCEffect;

typedef void (*EffectEmitCHandler)(EffectEmitCEffect *effect);

extern EffectEmitCSlot entity_altar_gem_slots[];
extern EffectEmitCHandler effect_orb_slot_handlers[];
extern u32 game_frame_counter;

void effect_emit_c_orb_slot_update(EffectEmitCEffect *effect);
void effect_emit_c_beam_init(EffectEmitCEffect *effect);
void effect_emit_c_glow_init(EffectEmitCEffect *effect);

#endif
