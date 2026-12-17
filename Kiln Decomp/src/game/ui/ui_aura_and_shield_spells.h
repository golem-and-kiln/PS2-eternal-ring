/* Release aura, target-locked aura, and shield spell state handlers (0x001B5EB0 - 0x001B6CD7). */
#ifndef ER_UI_UI_AURA_AND_SHIELD_SPELLS_H
#define ER_UI_UI_AURA_AND_SHIELD_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} UiAuraShieldVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    union {
        u32 raw;
        u8 bytes[4];
    } ctrl;       /* 0x1C */
} UiAuraShieldParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} UiAuraShieldParticleExtra;

typedef struct {
    u16 active;        /* 0x00 */
    u16 kind_id;       /* 0x02 */
    u32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    u8 pad_1C[0x30];   /* 0x1C */
    f32 charge_scale;  /* 0x4C */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    s32 damage;        /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[0x27];   /* 0x79 */
} __attribute__((aligned(8))) UiAuraShieldSpell;

typedef void (*UiAuraShieldStateFunc)(UiAuraShieldSpell *spell);

extern const UiAuraShieldVec4 wind_spell_unit_vec;
extern const UiAuraShieldVec4 wind_spell_gray_color;
extern const UiAuraShieldVec4 effect_color_127_vec4;
extern const UiAuraShieldVec4 wind_spell_triple_scale;

extern f32 effect_last_spawn_pos[];
extern UiAuraShieldParticleParams effect_particle_params;
extern UiAuraShieldParticleExtra effect_particle_extra;
extern UiAuraShieldStateFunc effect_spell_state_funcs[];
extern u32 game_frame_counter;
extern f32 sin_cos_table[];

extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(UiAuraShieldSpell *spell, s32 param, f32 scale);
extern UiAuraShieldSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w45_a_offset_pos_by_rot(UiAuraShieldSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(UiAuraShieldSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern void ui_menu_effect_calc_pulse_scale(UiAuraShieldSpell *spell, f32 *out_scale);
extern s32 ui_w36_j_spell_align_to_target(UiAuraShieldSpell *spell);
extern s32 ui_w36_j_spell_spawn_impact(UiAuraShieldSpell *spell);

void ui_release_aura_update(UiAuraShieldSpell *spell);
void ui_target_aura_init(UiAuraShieldSpell *spell);
void ui_target_aura_update(UiAuraShieldSpell *spell);
void ui_shield_spell_init(UiAuraShieldSpell *spell);
void ui_shield_spell_charge_update(UiAuraShieldSpell *spell);
void ui_shield_spell_fly_update(UiAuraShieldSpell *spell);

#endif
