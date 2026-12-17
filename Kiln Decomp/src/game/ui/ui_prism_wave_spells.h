/* Prism bolt impact and prism wave spell state handlers (0x001B2910 - 0x001B39DF). */
#ifndef ER_UI_UI_PRISM_WAVE_SPELLS_H
#define ER_UI_UI_PRISM_WAVE_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} UiPrismWaveVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} UiPrismWaveParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} UiPrismWaveParticleExtra;

typedef struct {
    u16 active;        /* 0x00 */
    u16 kind_id;       /* 0x02 */
    u32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    u8 pad_1C[0x08];   /* 0x1C */
    s32 palette_index; /* 0x24 */
    u8 pad_28[0x28];   /* 0x28 */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    s32 damage;        /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[0x27];   /* 0x79 */
} __attribute__((aligned(8))) UiPrismWaveSpell;

typedef void (*UiPrismWaveStateFunc)(UiPrismWaveSpell *spell);

extern const UiPrismWaveVec4 wind_spell_unit_vec;
extern const UiPrismWaveVec4 wind_spell_gray_color;
extern const UiPrismWaveVec4 wind_spell_triple_scale;
extern const f64 wind_spell_neg_half_pi;
extern const f64 wind_spell_three_quarter_pi;
extern const f64 wind_spell_neg_quarter_pi;
extern const UiPrismWaveVec4 prism_wave_fly_scale_vec4;
extern const UiPrismWaveVec4 prism_wave_fly_color_vec4;

extern f32 effect_last_spawn_pos[];
extern UiPrismWaveParticleParams effect_particle_params;
extern UiPrismWaveParticleExtra effect_particle_extra;
extern UiPrismWaveStateFunc effect_spell_state_funcs[];

extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(UiPrismWaveSpell *spell, s32 param, f32 scale);
extern UiPrismWaveSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w29_b_set_spell_faction(UiPrismWaveSpell *spell, s32 param);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void ui_prism_bolt_impact_update(UiPrismWaveSpell *spell);
void ui_prism_wave_charge_update(UiPrismWaveSpell *spell);
void ui_prism_wave_fly_update(UiPrismWaveSpell *spell);
void ui_prism_wave_impact_update(UiPrismWaveSpell *spell);
void ui_prism_palette_wave_charge_update(UiPrismWaveSpell *spell);
void ui_prism_palette_wave_fly_update(UiPrismWaveSpell *spell);
void ui_prism_palette_wave_impact_update(UiPrismWaveSpell *spell);

#endif
