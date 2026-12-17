/* Stalker orbit/target-facing AI and player spell projectile/ground-stream effects. */
#ifndef ER_PLAYER_PLAYER_STALKER_SPELL_OPS_H
#define ER_PLAYER_PLAYER_STALKER_SPELL_OPS_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    f32 mat[4][4];    /* 0x00 */
    f32 local_pos[4]; /* 0x40 */
    f32 rot[4];       /* 0x50 */
    u8 pad_60[0x2C];  /* 0x60 */
    u16 state_id;     /* 0x8C */
    u8 pad_8E[0x12];  /* 0x8E */
} PlayerStalkerBone;  /* 0xA0 */

typedef struct {
    PlayerStalkerBone bones[22]; /* 0x000 */
} PlayerStalkerModel;

typedef struct {
    u8 pad_00[0x50];          /* 0x000 */
    f32 world_mat[4][4];      /* 0x050 */
    f32 pos[4];               /* 0x090 */
    f32 rot[4];               /* 0x0A0 */
    u8 pad_B0[0x30];          /* 0x0B0 */
    PlayerStalkerModel *model;/* 0x0E0 */
    u8 pad_E4[0x63];          /* 0x0E4 */
    u8 anim_flags;            /* 0x147 */
} PlayerStalkerActor;

typedef struct {
    PlayerStalkerActor *actor; /* 0x000 */
    u8 pad_04[0x0C];           /* 0x004 */
    s32 action_timer;          /* 0x010 */
    u8 pad_14[0x1C];           /* 0x014 */
    f32 yaw_step;              /* 0x030 */
    f32 goal_x;                /* 0x034 */
    f32 goal_z;                /* 0x038 */
    f32 forward_speed;         /* 0x03C */
    u8 pad_40[0x2C];           /* 0x040 */
    s16 step_timer;            /* 0x06C */
    s16 step_state;            /* 0x06E */
    u8 pad_70[0x04];           /* 0x070 */
    u16 wait_timer;            /* 0x074 */
    u8 pad_76[0x1A];           /* 0x076 */
    f32 velocity[4];           /* 0x090 */
    u8 pad_A0[0x90];           /* 0x0A0 */
    f32 *target_pos;           /* 0x130 */
    f32 *target_rot;           /* 0x134 */
} PlayerStalkerCtrl;

typedef struct {
    sceVu0FVECTOR vec;
} PlayerSpellVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} PlayerSpellParticleCfg;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} PlayerSpellParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x34]; /* 0x1C */
    f32 pos[4];      /* 0x50 */
    f32 vel[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[2];    /* 0x79 */
    s8 se_slot;      /* 0x7B */
    u8 pad_7C[0x24]; /* 0x7C */
} __attribute__((aligned(8))) PlayerSpellEffect;

typedef void (*PlayerSpellStateFn)(PlayerSpellEffect *spell);
typedef s32 (*PlayerSpellMoveFn)(PlayerSpellEffect *spell);

extern f32 player_stalker_chase_speed;
extern f32 player_stalker_speed_decay;
extern f32 player_stalker_peer_avoid_dist;
extern f32 player_stalker_orbit_offset_dist;
extern f32 player_stalker_orbit_arrive_dist;
extern f32 player_stalker_chase_min_frames;
extern f32 player_stalker_chase_max_frames;
extern f32 stalker_chase_turn_accel_deg;
extern f32 player_stalker_turn_damp_scale;
extern f32 stalker_chase_init_turn_deg;
extern f32 player_stalker_turn_rate_max;

extern PlayerSpellParticleCfg effect_particle_params;
extern PlayerSpellParticleExtra effect_particle_extra;
extern const PlayerSpellVec4 effect_scale_one_vec4;
extern const PlayerSpellVec4 effect_color_128_vec4;
extern const PlayerSpellVec4 effect_scale_half_vec4;
extern const PlayerSpellVec4 effect_scale_half_rgba_vec4;
extern f32 effect_last_spawn_pos[];
extern PlayerSpellStateFn effect_spell_state_funcs[];
extern PlayerSpellMoveFn effect_spell_move_ground_fn;
extern f32 sin_cos_table[];
extern u32 game_frame_counter;

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);
extern s32 entity_act_d_rand_percent(void);
extern f32 entity_act_h_rand_signed_range_f32(f32 min_val, f32 max_val);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern f32 entity_ctrl_yaw_diff_to_target(void *ctrl);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern PlayerStalkerCtrl *entity_w49_c_find_nearest_peer(void *ctrl, f32 max_dist);
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern void map_accel_clamped_turn_rate(f32 *yaw_vel, f32 delta_deg, f32 max_deg);
extern void map_decay_clamped_turn_rate(f32 *yaw_vel, f32 scale, f32 max_deg);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(PlayerSpellEffect *spell, s32 param, f32 scale);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

extern void player_stalker_idle(void *ctrl);
extern void player_stalker_hover_pause(void *ctrl);
extern void map_w48_b_stalker_spit_attack(void *ctrl, void *actor);

void player_stalker_alert_rise(PlayerStalkerCtrl *ctrl);
void player_stalker_orbit_chase(PlayerStalkerCtrl *ctrl, PlayerStalkerActor *actor);
void player_stalker_face_target(PlayerStalkerCtrl *ctrl);
void player_spell_proj_init(PlayerSpellEffect *spell);
void player_spell_proj_fly(PlayerSpellEffect *spell);
void player_spell_proj_impact(PlayerSpellEffect *spell);
void player_spell_ground_stream_init(PlayerSpellEffect *spell);
void player_spell_ground_stream_update(PlayerSpellEffect *spell);

#endif
