/* Spell release, shield dispatcher, flame orb, and bolt initialization helpers. */
#ifndef ER_UI_UI_PANEL_A_H
#define ER_UI_UI_PANEL_A_H

#include "common.h"
#include <stdlib.h>

typedef struct {
    u16 active;      /* 0x00 */
    u16 kind_id;     /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    s32 phase_timer; /* 0x1C */
    u8 pad_20[0x10]; /* 0x20 */
    f32 speed;       /* 0x30 */
    f32 drag;        /* 0x34 */
    f32 scale;       /* 0x38 */
    u8 pad_3C[0x14]; /* 0x3C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    u8 pad_70[0x08]; /* 0x70 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) UiPanelASpell;

typedef union {
    u64 raw;
    struct {
        s32 low;
        s32 high;
    } words;
} UiPanelAParticleTag;

typedef struct {
    UiPanelAParticleTag tag; /* 0x00 */
    s32 life;                /* 0x08 */
    s32 fade;                /* 0x0C */
    s32 param_10;            /* 0x10 */
    s32 param_14;            /* 0x14 */
    s32 param_18;            /* 0x18 */
    u32 ctrl;                /* 0x1C */
} UiPanelAParticleParams;

typedef void (*UiPanelAFunc)(UiPanelASpell *spell);

extern f32 sin_cos_table[];
extern UiPanelAParticleParams effect_particle_params;
extern UiPanelAFunc ui_shield_spell_funcs[];

extern void item_w44_c_copy_block64(s32 *params, void *dst);
extern void effect_w45_a_offset_pos_by_rot(UiPanelASpell *spell, f32 speed);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(UiPanelASpell *spell);
extern void effect_w29_b_set_spell_faction(UiPanelASpell *spell, s32 param);

void ui_panel_a_release_effect(UiPanelASpell *spell);
void ui_panel_a_update_shield_b(UiPanelASpell *spell);
void ui_panel_a_init_flame_orb(UiPanelASpell *spell);
void ui_panel_a_step_flame_orb(UiPanelASpell *spell);
void ui_panel_a_init_bolt(UiPanelASpell *spell);

#endif
