/* Bound spell emitters and ground-following wave spell handlers (0x001B4DA8 - 0x001B5E63). */
#ifndef ER_UI_UI_EMITTER_AND_GROUND_SPELLS_H
#define ER_UI_UI_EMITTER_AND_GROUND_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} UiEmitterVec4;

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
} UiEmitterParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} UiEmitterParticleExtra;

typedef struct {
    u8 pad_00[0x18]; /* 0x00 */
    f32 speed;       /* 0x18 */
} UiEmitterSpellMeta;

typedef struct {
    u16 active;                /* 0x00 */
    u16 kind_id;               /* 0x02 */
    u32 timer;                 /* 0x04 */
    void *owner;               /* 0x08 */
    u32 flags;                 /* 0x0C */
    s32 max_timer;             /* 0x10 */
    s32 sub_timer;             /* 0x14 */
    s32 state;                 /* 0x18 */
    u8 pad_1C[0x08];           /* 0x1C */
    s32 active_slot;           /* 0x24 */
    u8 pad_28[0x28];           /* 0x28 */
    f32 pos[4];                /* 0x50 */
    f32 rot[4];                /* 0x60 */
    s32 kind;                  /* 0x70 */
    UiEmitterSpellMeta *meta;  /* 0x74 */
    s8 active_flag;            /* 0x78 */
    u8 pad_79[0x02];           /* 0x79 */
    s8 se_slot;                /* 0x7B */
    u8 pad_7C[0x24];           /* 0x7C */
} __attribute__((aligned(8))) UiEmitterSpell;

typedef void (*UiEmitterStateFunc)(UiEmitterSpell *spell);

extern const UiEmitterVec4 wind_spell_unit_vec;
extern const UiEmitterVec4 wind_spell_gray_color;
extern const UiEmitterVec4 ui_emitter_double_scale_vec4;
extern f32 ui_ground_wave_color_bias_r;

extern f32 effect_last_spawn_pos[];
extern UiEmitterParticleParams effect_particle_params;
extern UiEmitterParticleExtra effect_particle_extra;
extern UiEmitterStateFunc effect_spell_state_funcs[];
extern u32 game_frame_counter;
extern f32 sin_cos_table[];

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern UiEmitterSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w33_c_find_spell_target(UiEmitterSpell *spell);
extern void effect_w45_a_offset_pos_by_rot(UiEmitterSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(UiEmitterSpell *spell);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(UiEmitterSpell *spell, s32 param, f32 scale);
extern void ui_spawn_ring_burst_sparks(UiEmitterSpell *spell);
extern void menu_spell_clear_extra(UiEmitterSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);

void ui_emitter_a_spell_init(UiEmitterSpell *spell);
void ui_emitter_a_charge_update(UiEmitterSpell *spell);
void ui_emitter_a_impact_update(UiEmitterSpell *spell);
void ui_emitter_b_charge_update(UiEmitterSpell *spell);
void ui_emitter_b_fly_update(UiEmitterSpell *spell);
void ui_ground_wave_spell_update(UiEmitterSpell *spell);
s32 ui_ground_wave_step_floor(UiEmitterSpell *spell);

#endif
