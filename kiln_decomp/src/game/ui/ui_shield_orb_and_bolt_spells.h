/* Shield impact, flame orb, bolt, gravity orb, and ring spark spiral spell handlers. */
#ifndef ER_UI_UI_SHIELD_ORB_AND_BOLT_SPELLS_H
#define ER_UI_UI_SHIELD_ORB_AND_BOLT_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} UiShieldOrbBoltVec4;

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
} UiShieldOrbBoltParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} UiShieldOrbBoltParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 kind_id;     /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x18]; /* 0x1C */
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
} __attribute__((aligned(8))) UiShieldOrbBoltSpell;

typedef void (*UiShieldOrbBoltStateFunc)(UiShieldOrbBoltSpell *spell);
typedef s32 (*UiShieldOrbBoltMoveFunc)(UiShieldOrbBoltSpell *spell);

extern const UiShieldOrbBoltVec4 wind_spell_unit_vec;
extern const UiShieldOrbBoltVec4 wind_spell_gray_color;
extern const UiShieldOrbBoltVec4 effect_color_127_vec4;
extern const UiShieldOrbBoltVec4 wind_spell_triple_scale;
extern const UiShieldOrbBoltVec4 effect_color_127_64_vec4;
extern const f64 wind_spell_neg_half_pi;
extern const f64 wind_spell_three_quarter_pi;
extern const f64 wind_spell_neg_quarter_pi;

extern f32 effect_last_spawn_pos[];
extern UiShieldOrbBoltParticleParams effect_particle_params;
extern UiShieldOrbBoltParticleExtra effect_particle_extra;
extern UiShieldOrbBoltStateFunc effect_spell_state_funcs[];
extern UiShieldOrbBoltMoveFunc effect_spell_gravity_move_funcs[];
extern f32 sin_cos_table[];

extern void Vector_Copy(void *dst, void *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(UiShieldOrbBoltSpell *spell, s32 param, f32 scale);
extern void effect_w29_b_set_spell_faction(UiShieldOrbBoltSpell *spell, s32 param);
extern void effect_w33_c_find_spell_target(void);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern void ui_panel_a_step_flame_orb(UiShieldOrbBoltSpell *spell);

void ui_shield_spell_impact_update(UiShieldOrbBoltSpell *spell);
void ui_flame_orb_spell_update(UiShieldOrbBoltSpell *spell);
void ui_bolt_spell_update(UiShieldOrbBoltSpell *spell);
void ui_gravity_orb_spell_init(UiShieldOrbBoltSpell *spell);
void ui_gravity_orb_spell_update(UiShieldOrbBoltSpell *spell);
void ui_ring_spark_spiral_update(UiShieldOrbBoltSpell *spell);

#endif
