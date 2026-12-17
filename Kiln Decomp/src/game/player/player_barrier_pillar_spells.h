/* Player burst rays, pillar spell states, barrier spell, and target barrage handlers. */
#ifndef ER_PLAYER_PLAYER_BARRIER_PILLAR_SPELLS_H
#define ER_PLAYER_PLAYER_BARRIER_PILLAR_SPELLS_H

#include "common.h"
#include <stdio.h>
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} PlayerBarrierSpellVec4;

typedef union {
    u64 raw;
    struct {
        s32 life;
        s32 fade;
    } words;
} PlayerBarrierParticleTag;

typedef struct {
    PlayerBarrierParticleTag tag; /* 0x00 */
    s32 param_08;                 /* 0x08 */
    s32 param_0C;                 /* 0x0C */
    s32 param_10;                 /* 0x10 */
    s32 param_14;                 /* 0x14 */
    s32 param_18;                 /* 0x18 */
    u32 ctrl;                     /* 0x1C */
} PlayerBarrierParticleCfg;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} PlayerBarrierParticleExtra;

typedef struct {
    u8 pad_00[0xE8]; /* 0x00 */
    u16 flags;       /* 0xE8 */
} PlayerBarrierEffectActor;

typedef struct {
    u8 pad_00[0x04];                 /* 0x00 */
    PlayerBarrierEffectActor *actor; /* 0x04 */
} PlayerBarrierEffectSlot;

typedef struct {
    u8 pad_00[0xE4];       /* 0x000 */
    f32 eye_height_offset; /* 0x0E4 */
    u8 pad_E8[0xAC];       /* 0x0E8 */
    s32 aura_timer_a;      /* 0x194 */
} PlayerBarrierRenderCtrl;

typedef struct {
    f32 pos[4]; /* 0x00 */
} PlayerBarrierCameraView;

typedef struct {
    u16 active;                          /* 0x00 */
    u16 pad_02;                          /* 0x02 */
    u32 timer;                           /* 0x04 */
    void *owner;                         /* 0x08 */
    u32 flags;                           /* 0x0C */
    s32 max_timer;                       /* 0x10 */
    s32 sub_timer;                       /* 0x14 */
    s32 state;                           /* 0x18 */
    s32 phase_timer;                     /* 0x1C */
    void *target;                        /* 0x20 */
    void *active_slot;                   /* 0x24 */
    PlayerBarrierEffectSlot *effect_slot; /* 0x28 */
    u8 pad_2C[0x24];                     /* 0x2C */
    f32 pos[4];                          /* 0x50 */
    f32 rot[4];                          /* 0x60 */
    s32 kind;                            /* 0x70 */
    void *meta;                          /* 0x74 */
    s8 active_flag;                      /* 0x78 */
    u8 pad_79[2];                        /* 0x79 */
    s8 se_slot;                          /* 0x7B */
    u8 pad_7C[0x24];                     /* 0x7C */
} __attribute__((aligned(8))) PlayerBarrierSpellSlot;

extern f32 sin_cos_table[];
extern PlayerBarrierCameraView game_camera;
extern PlayerBarrierRenderCtrl player_render_work;
extern PlayerBarrierParticleCfg effect_particle_params;
extern PlayerBarrierParticleExtra effect_particle_extra;
extern f32 effect_last_spawn_pos[];
extern const PlayerBarrierSpellVec4 effect_scale_one_vec4;
extern const PlayerBarrierSpellVec4 effect_color_128_vec4;
extern const PlayerBarrierSpellVec4 map_spell_default_color;
extern const PlayerBarrierSpellVec4 player_pillar_scale_two_vec4;
extern const PlayerBarrierSpellVec4 effect_color_255_128_vec4;
extern const PlayerBarrierSpellVec4 player_barrier_scale_vec4;

extern void gfx_update_model_anim(PlayerBarrierEffectActor *entity);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(PlayerBarrierSpellSlot *spell, s32 param, f32 scale);
extern void ring_pillar_vfx_emit_aura_column(PlayerBarrierSpellSlot *spell, s32 angle, f32 scale);
extern void player_emit_pillar_rising_sparks(PlayerBarrierSpellSlot *spell, s32 timer);
extern void player_emit_pillar_ground_dust(f32 *pos);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 fade);
extern void effect_w29_b_set_spell_faction(PlayerBarrierSpellSlot *spell, s32 param);
extern PlayerBarrierSpellSlot *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);
extern void effect_w45_a_offset_pos_by_rot(PlayerBarrierSpellSlot *spell, f32 radius);
extern void menu_spell_clear_extra(PlayerBarrierSpellSlot *spell);
extern PlayerBarrierSpellSlot *menu_spell_find_matching_slot(PlayerBarrierSpellSlot *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern f32 player_w33_d_calc_cam_dist_atten(PlayerBarrierSpellSlot *spell, f32 max_dist);
extern void player_w33_d_emit_ring_burst(f32 *pos);
extern void player_w33_d_emit_target_aura(PlayerBarrierSpellSlot *spell, f32 scale_factor);
extern void player_w33_d_noop(void);
extern s32 player_w33_d_snap_to_target_center(PlayerBarrierSpellSlot *spell);
extern void ring_cast_e_emit_ring_wave(PlayerBarrierSpellSlot *spell, s32 angle);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);
extern s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);

void player_spell_emit_burst_beams(void);
void player_pillar_spell_charge(PlayerBarrierSpellSlot *spell);
void player_pillar_spell_active(PlayerBarrierSpellSlot *spell);
void player_pillar_spell_fade(PlayerBarrierSpellSlot *spell);
void player_barrier_spell_init(PlayerBarrierSpellSlot *spell);
void player_barrier_spell_update(PlayerBarrierSpellSlot *spell);
void player_target_barrage_update(PlayerBarrierSpellSlot *spell);

#endif
