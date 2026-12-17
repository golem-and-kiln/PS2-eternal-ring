/* Nova burst orb update, orb A setup/flare, and bolt-arc beam emitter helpers. */
#ifndef ER_EFFECT_EFFECT_ORB_EMITTERS_H
#define ER_EFFECT_EFFECT_ORB_EMITTERS_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} EffectOrbVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectOrbParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectOrbParticleExtra;

typedef struct {
    s32 ids[4];
} EffectOrbBoltIdTable;

typedef struct {
    u16 active;        /* 0x00 */
    u16 spell_id;      /* 0x02 */
    u32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    u32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    u8 pad_1C[0x14];   /* 0x1C */
    f32 start_pos[3];  /* 0x30 */
    f32 end_pos[3];    /* 0x3C */
    u8 pad_48[0x08];   /* 0x48 */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    u8 *meta;          /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[0x02];   /* 0x79 */
    s8 se_slot;        /* 0x7B */
    u8 pad_7C[0x24];   /* 0x7C */
} __attribute__((aligned(8))) EffectOrbSpell;

typedef void (*EffectOrbStateFunc)(EffectOrbSpell *spell);

extern EffectOrbParticleParams effect_particle_params;
extern EffectOrbParticleExtra effect_particle_extra;
extern const EffectOrbVec4 effect_scale_one_vec4;
extern const EffectOrbVec4 effect_color_128_vec4;
extern const EffectOrbVec4 player_burst_spark_color_vec4;
extern const EffectOrbBoltIdTable effect_bolt_particle_ids;
extern const EffectOrbVec4 effect_bolt_glow_color_vec4;
extern EffectOrbStateFunc effect_spell_state_funcs[];
extern u32 game_frame_counter;
extern u8 *spell_def_table;

extern void Sound_StopOrFadeSeSlot(s32 slot_index, s32 fade);
extern s32 Timer_GetTicks(void);
extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void Vector_Copy(void *dst, void *src);
extern s32 core_find_stage_floor_y(f32 *pos, f32 *out_y);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_aim_rot_toward(f32 *pos, f32 *rot, f32 *target_pos, f32 max_angle);
extern void effect_w29_b_set_spell_faction(EffectOrbSpell *spell, s32 faction);
extern EffectOrbSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 alpha);
extern void effect_w46_e_bind_spell_target(EffectOrbSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 se_id, s32 packed_param, f32 *pos, f32 range);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);

void effect_nova_orb_update(EffectOrbSpell *spell);
void effect_orb_a_init(EffectOrbSpell *spell);
void effect_orb_a_flare(EffectOrbSpell *spell);
void effect_orb_b_beam_update(EffectOrbSpell *spell);

#endif
