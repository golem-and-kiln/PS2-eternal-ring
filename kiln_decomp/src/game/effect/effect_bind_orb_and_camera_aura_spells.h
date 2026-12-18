/* Bind orb seeking/holding spells and camera-centered aura burst spell declarations. */
#ifndef ER_EFFECT_EFFECT_BIND_ORB_AND_CAMERA_AURA_SPELLS_H
#define ER_EFFECT_EFFECT_BIND_ORB_AND_CAMERA_AURA_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectBindOrbVec4;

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
} EffectBindOrbParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectBindOrbParticleExtra;

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4];      /* 0x090 */
    u8 pad_A0[0x78]; /* 0x0A0 */
    f32 height;      /* 0x118 */
} EffectBindOrbActorData;

typedef struct {
    EffectBindOrbActorData *actor; /* 0x000 */
    u8 pad_04[0x60];               /* 0x004 */
    s16 health;                    /* 0x064 */
    u8 pad_66[0x11A];              /* 0x066 */
} EffectBindOrbActorSlot;

typedef struct {
    u16 active;                     /* 0x00 */
    u16 spell_id;                   /* 0x02 */
    u32 timer;                      /* 0x04 */
    void *owner;                    /* 0x08 */
    u32 flags;                      /* 0x0C */
    u32 max_timer;                  /* 0x10 */
    s32 sub_timer;                  /* 0x14 */
    s32 state;                      /* 0x18 */
    u8 pad_1C[0x04];                /* 0x1C */
    EffectBindOrbActorSlot *target; /* 0x20 */
    u8 pad_24[0x1C];                /* 0x24 */
    f32 target_scale;               /* 0x40 */
    u8 pad_44[0x0C];                /* 0x44 */
    f32 pos[4];                     /* 0x50 */
    f32 rot[4];                     /* 0x60 */
    s32 kind;                       /* 0x70 */
    void *meta;                     /* 0x74 */
    s8 active_flag;                 /* 0x78 */
    u8 pad_79[0x02];                /* 0x79 */
    s8 se_slot;                     /* 0x7B */
    u8 pad_7C[0x24];                /* 0x7C */
} __attribute__((aligned(8))) EffectBindOrbSpell;

typedef void (*EffectBindOrbStateFunc)(EffectBindOrbSpell *spell);

extern EffectBindOrbParticleParams effect_particle_params;
extern EffectBindOrbParticleExtra effect_particle_extra;
extern const EffectBindOrbVec4 effect_scale_one_vec4;
extern const EffectBindOrbVec4 effect_color_128_vec4;
extern EffectBindOrbStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern f32 game_camera[];
extern f32 player_eye_height_offset[];
extern f32 sin_cos_table[];
extern u32 game_frame_counter;
extern f32 effect_neg_zero_alt_f32;

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern void Vector_Copy(void *dst, void *src);
extern void effect_w29_b_max_actor_mark(EffectBindOrbActorSlot *target, s32 value);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w33_c_find_spell_target(EffectBindOrbSpell *spell);
extern s32 effect_w33_c_follow_target_center(EffectBindOrbSpell *spell);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(EffectBindOrbSpell *spell, s32 param, f32 scale);
extern void menu_spell_clear_extra(EffectBindOrbSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern f32 ring_cast_e_get_target_scale(EffectBindOrbSpell *spell);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);

void effect_bind_orb_cast_update(EffectBindOrbSpell *spell);
void effect_bind_orb_seek_update(EffectBindOrbSpell *spell);
void effect_bind_orb_hold_update(EffectBindOrbSpell *spell);
void effect_camera_aura_burst_update(EffectBindOrbSpell *spell);

#endif
