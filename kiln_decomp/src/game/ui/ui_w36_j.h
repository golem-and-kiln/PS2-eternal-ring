/* Spell impact spawner and target alignment helpers (0x001B9E88 - 0x001BA037). */
#ifndef ER_UI_UI_W36_J_H
#define ER_UI_UI_W36_J_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4];      /* 0x090 */
    f32 rot[4];      /* 0x0A0 */
    u8 pad_B0[0x68]; /* 0x0B0 */
    f32 height;      /* 0x118 */
} UiW36JActor;

typedef struct {
    UiW36JActor *actor; /* 0x00 */
    u8 pad_04[0x56];    /* 0x04 */
    u8 flags;           /* 0x5A */
} UiW36JTargetSlot;

typedef struct {
    u16 active;               /* 0x00 */
    u16 pad_02;               /* 0x02 */
    u32 timer;                /* 0x04 */
    UiW36JTargetSlot *target; /* 0x08 */
    u32 flags;                /* 0x0C */
    u8 pad_10[0x40];          /* 0x10 */
    f32 pos[4];               /* 0x50 */
    f32 rot[4];               /* 0x60 */
    s32 kind;                 /* 0x70 */
    s32 damage;               /* 0x74 */
} UiW36JSpell;

typedef void (*UiW36JStateFunc)(UiW36JSpell *spell);

extern f32 sin_cos_table[];
extern UiW36JStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern void Vector_Copy(void *dst, void *src);
extern s32 effect_check_spell_hit(UiW36JSpell *spell, s32 param, f32 scale);
extern UiW36JSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);

s32 ui_w36_j_spell_spawn_impact(UiW36JSpell *spell);
s32 ui_w36_j_spell_align_to_target(UiW36JSpell *spell);

#endif
