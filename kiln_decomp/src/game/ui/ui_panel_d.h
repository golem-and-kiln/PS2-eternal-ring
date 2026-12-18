/* Ring spell meteor, spark burst, pillar dispatcher, and core orb effect handlers. */
#ifndef ER_UI_UI_PANEL_D_H
#define ER_UI_UI_PANEL_D_H

#include "common.h"
#include <libvu0.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    sceVu0FVECTOR vec;
} UiPanelDVec4;

typedef struct {
    u16 active;     /* 0x00 */
    u16 pad_02;     /* 0x02 */
    u8 pad_04[0x8]; /* 0x04 */
    s32 param_0C;   /* 0x0C */
} UiPanelDOrbNode;

typedef struct {
    u16 active;      /* 0x00 */
    u16 kind_id;     /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    union {
        s32 state;
        UiPanelDOrbNode *orb;
    } effect;        /* 0x18 */
    u8 pad_1C[0x14]; /* 0x1C */
    f32 speed;       /* 0x30 */
    f32 drag;        /* 0x34 */
    f32 scale;       /* 0x38 */
    u8 pad_3C[0x14]; /* 0x3C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    u8 pad_70[0x8];  /* 0x70 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) UiPanelDSpell;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} UiPanelDParticleParams;

typedef void (*UiPanelDFunc)(UiPanelDSpell *spell);

extern f32 sin_cos_table[];
extern UiPanelDParticleParams effect_particle_params;
extern UiPanelDFunc ui_pillar_state_funcs[];
extern const UiPanelDVec4 wind_spell_unit_vec;
extern const UiPanelDVec4 wind_spell_white_color;
extern u32 game_frame_counter;

extern void item_w44_c_copy_block64(s32 *params, void *dst);
extern void effect_w45_a_offset_pos_by_rot(UiPanelDSpell *spell, f32 speed);
extern void effect_w29_b_set_spell_faction(UiPanelDSpell *spell, s32 param);
extern void ui_spawn_core_orb_sparks(UiPanelDSpell *spell);
extern void ui_menu_effect_pulse_core_orb(UiPanelDSpell *spell);
extern void ui_menu_effect_spawn_core_orb(UiPanelDSpell *spell);

void ui_panel_d_init_meteor(UiPanelDSpell *spell);
void ui_panel_d_advance_pos(UiPanelDSpell *spell);
void ui_panel_d_init_spark_burst(UiPanelDSpell *spell);
void ui_panel_d_init_pillar(UiPanelDSpell *spell);
void ui_panel_d_update_pillar(UiPanelDSpell *spell);
void ui_panel_d_init_core_orb(UiPanelDSpell *spell);
void ui_panel_d_update_core_orb(UiPanelDSpell *spell);

#endif
