/* Wind blade, tornado, and cyclone spell state handlers (0x001B0398 - 0x001B1574). */
#ifndef ER_UI_UI_WIND_SPELLS_H
#define ER_UI_UI_WIND_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} UiWindSpellVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} UiWindParticleConfig;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} UiWindParticleExtra;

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
    s32 kind;        /* 0x70 */
    s32 damage;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) UiWindSpell;

typedef void (*UiWindStateFunc)(UiWindSpell *spell);

extern f32 wind_spell_jitter_table[];
extern const UiWindSpellVec4 wind_spell_unit_vec;
extern const UiWindSpellVec4 wind_spell_gray_color;
extern const UiWindSpellVec4 wind_spell_white_color;
extern const UiWindSpellVec4 wind_spell_triple_scale;
extern const f64 wind_spell_neg_half_pi;
extern const f64 wind_spell_three_quarter_pi;
extern const f64 wind_spell_neg_quarter_pi;

extern f32 effect_last_spawn_pos[];
extern UiWindParticleConfig effect_particle_params;
extern UiWindParticleExtra effect_particle_extra;
extern UiWindStateFunc effect_spell_state_funcs[];
extern u32 game_frame_counter;

extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(UiWindSpell *spell, s32 param, f32 scale);
extern UiWindSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern void ui_panel_c_step_wind_blade(UiWindSpell *spell);

void ui_wind_blade_update(UiWindSpell *spell);
void ui_tornado_charge_update(UiWindSpell *spell);
void ui_tornado_fly_update(UiWindSpell *spell);
void ui_tornado_impact_update(UiWindSpell *spell);
void ui_cyclone_fly_update(UiWindSpell *spell);

#endif
