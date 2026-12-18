/* Wind spell initialization, motion step, and state dispatchers. */
#ifndef ER_UI_UI_PANEL_C_H
#define ER_UI_UI_PANEL_C_H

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
} __attribute__((aligned(8))) UiPanelCSpell;

typedef void (*UiPanelCFunc)(UiPanelCSpell *spell);

extern f32 sin_cos_table[];
extern UiPanelCFunc ui_tornado_state_funcs[];
extern UiPanelCFunc ui_cyclone_state_funcs[];
extern UiPanelCFunc ui_ring_burst_state_funcs[];

extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern void effect_w45_a_offset_pos_by_rot(UiPanelCSpell *spell, f32 speed);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(UiPanelCSpell *spell);

void ui_panel_c_init_wind_blade(UiPanelCSpell *spell);
void ui_panel_c_step_wind_blade(UiPanelCSpell *spell);
void ui_panel_c_init_tornado(UiPanelCSpell *spell);
void ui_panel_c_dispatch_tornado(UiPanelCSpell *spell);
void ui_panel_c_init_cyclone(UiPanelCSpell *spell);
void ui_panel_c_dispatch_cyclone(UiPanelCSpell *spell);
void ui_panel_c_init_gale(UiPanelCSpell *spell);
void ui_panel_c_dispatch_gale(UiPanelCSpell *spell);

#endif
