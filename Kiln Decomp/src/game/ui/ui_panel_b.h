/* Ring spell bolt initialization and state dispatchers (0x001B2230 - 0x001B3498). */
#ifndef ER_UI_UI_PANEL_B_H
#define ER_UI_UI_PANEL_B_H

#include "common.h"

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
    void *target;    /* 0x20 */
    s32 variant;     /* 0x24 */
    u8 pad_28[0x28]; /* 0x28 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) UiPanelBSpell;

typedef void (*UiPanelBFunc)(UiPanelBSpell *spell);

extern UiPanelBFunc ui_panel_b_bolt_a_state_funcs[];
extern UiPanelBFunc ui_prism_wave_spell_funcs[];
extern UiPanelBFunc ui_prism_bolt_state_funcs[];

extern void effect_w45_a_offset_pos_by_rot(UiPanelBSpell *spell, f32 speed);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(UiPanelBSpell *spell);

void ui_panel_b_bolt_a_init(UiPanelBSpell *spell);
void ui_panel_b_bolt_a_update(UiPanelBSpell *spell);
void ui_panel_b_bolt_b_init(UiPanelBSpell *spell);
void ui_panel_b_bolt_b_update(UiPanelBSpell *spell);
void ui_panel_b_bolt_c_init(UiPanelBSpell *spell);
void ui_panel_b_bolt_c_update(UiPanelBSpell *spell);

#endif
