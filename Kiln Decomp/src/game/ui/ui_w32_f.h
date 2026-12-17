/* Spell initialization and state dispatchers (0x001B5298 - 0x001B5334, 0x001B5568 - 0x001B55E8). */
#ifndef ER_UI_UI_W32_F_H
#define ER_UI_UI_W32_F_H

#include "common.h"
#include "math/vu0.h"

typedef struct {
    u16 active;        /* 0x00 */
    u16 kind_id;       /* 0x02 */
    s32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    s32 phase_timer;   /* 0x1C */
    void *target;      /* 0x20 */
    s32 active_slot;   /* 0x24 */
    u8 pad_28[0x28];   /* 0x28 */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    s32 damage;        /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[0x27];   /* 0x79 */
} __attribute__((aligned(8))) UiW32FSpell;

typedef void (*UiW32FStateFunc)(UiW32FSpell *spell);

extern UiW32FStateFunc ui_w32_f_spell_a_state_funcs[];

extern void effect_w45_a_offset_pos_by_rot(UiW32FSpell *spell, f32 radius);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(UiW32FSpell *spell);

void ui_w32_f_spell_a_init(UiW32FSpell *spell);
void ui_w32_f_spell_a_update(UiW32FSpell *spell);
void ui_w32_f_spell_b_init(UiW32FSpell *spell);

#endif
