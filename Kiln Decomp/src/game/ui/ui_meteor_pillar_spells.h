/* Meteor, spark burst, falling orb, and pillar spell effect handlers (0x001B3B08 - 0x001B4BDF). */
#ifndef ER_UI_UI_METEOR_PILLAR_SPELLS_H
#define ER_UI_UI_METEOR_PILLAR_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} UiMeteorPillarVec4;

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
} UiMeteorPillarParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} UiMeteorPillarParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 kind_id;     /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x14]; /* 0x1C */
    f32 speed;       /* 0x30 */
    f32 vel_y;       /* 0x34 */
    f32 scale;       /* 0x38 */
    f32 base_scale;  /* 0x3C */
    u8 pad_40[0x10]; /* 0x40 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    s32 damage;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) UiMeteorPillarSpell;

typedef s32 (*UiMeteorPillarMoveFunc)(UiMeteorPillarSpell *spell);

extern f32 effect_last_spawn_pos[];
extern UiMeteorPillarParticleParams effect_particle_params;
extern UiMeteorPillarParticleExtra effect_particle_extra;
extern u32 game_frame_counter;
extern UiMeteorPillarMoveFunc effect_spell_gravity_move_funcs[];
extern const UiMeteorPillarVec4 wind_spell_unit_vec;
extern const UiMeteorPillarVec4 wind_spell_gray_color;
extern const UiMeteorPillarVec4 effect_color_127_vec4;
extern const f64 wind_spell_neg_half_pi;
extern const f64 wind_spell_three_quarter_pi;
extern const f64 wind_spell_neg_quarter_pi;
extern const UiMeteorPillarVec4 pillar_spell_down_rot_vec4;

extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void Vector_Copy(void *dst, void *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(UiMeteorPillarSpell *spell, s32 param, f32 scale);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 ui_menu_effect_is_above_ground(UiMeteorPillarSpell *spell, f32 *out_pos);
extern void ui_panel_d_advance_pos(UiMeteorPillarSpell *spell);
extern void ui_spawn_spell_spark_scatter(UiMeteorPillarSpell *spell);
extern void ui_spawn_spell_palette_scatter(UiMeteorPillarSpell *spell);

void ui_meteor_spell_update(UiMeteorPillarSpell *spell);
void ui_spark_burst_spell_update(UiMeteorPillarSpell *spell);
void ui_falling_orb_spell_init(UiMeteorPillarSpell *spell);
void ui_falling_orb_spell_update(UiMeteorPillarSpell *spell);
void ui_pillar_spell_drop_update(UiMeteorPillarSpell *spell);
void ui_pillar_spell_burst_update(UiMeteorPillarSpell *spell);

#endif
