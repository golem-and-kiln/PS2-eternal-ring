/* Zone B pursue/cleanup, enemy strafe pursue, beholder steering, and lurker watch/strafe handlers. */
#ifndef ER_MAP_MAP_ENEMY_PURSUE_AI_H
#define ER_MAP_MAP_ENEMY_PURSUE_AI_H

#include "common.h"
#include "core/game.h"
#include "map/map_behav.h"
#include "map/map_w31_c.h"
#include "map/map_w46_f.h"
#include "map/map_w49_d.h"
#include "map/map_zone_b.h"

typedef struct {
    MapZoneBActor *actor; /* 0x000 */
    u8 pad_04[0x0C];      /* 0x004 */
    s32 action_timer;     /* 0x010 */
    u8 pad_14[0x1C];      /* 0x014 */
    f32 vel_scale;        /* 0x030 */
    u8 pad_34[0x20];      /* 0x034 */
    f32 jump_height;      /* 0x054 */
    u8 pad_58[0x14];      /* 0x058 */
    s16 step_timer;       /* 0x06C */
    s16 step_state;       /* 0x06E */
    u8 pad_70[0x4C];      /* 0x070 */
    void *prev_step_fn;   /* 0x0BC */
    u8 pad_C0[0x70];      /* 0x0C0 */
    f32 *target_pos;      /* 0x130 */
} MapZoneBPursueCtrl;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} MapEnemyStrafeActor;

typedef struct {
    MapEnemyStrafeActor *actor; /* 0x00 */
    u16 entity_id;              /* 0x04 */
    u8 pad_06[0x02];            /* 0x06 */
    s8 anim_sub;                /* 0x08 */
    u8 pad_09[0x07];            /* 0x09 */
    s32 action_timer;           /* 0x10 */
    s32 approach_timer;         /* 0x14 */
    s32 strafe_blocked_timer;   /* 0x18 */
    s32 orbit_total_timer;      /* 0x1C */
    s32 orbit_switch_timer;     /* 0x20 */
    u8 pad_24[0x0C];            /* 0x24 */
    f32 orbit_dist;             /* 0x30 */
    u8 pad_34[0x18];            /* 0x34 */
    f32 orbit_dir;              /* 0x4C */
    u8 pad_50[0x1C];            /* 0x50 */
    s16 step_timer;             /* 0x6C */
    s16 step_state;             /* 0x6E */
    u8 pad_70[0x08];            /* 0x70 */
    u8 collision_flags;         /* 0x78 */
} MapEnemyStrafeCtrl;

typedef struct {
    u8 pad_00[0x38];   /* 0x000 */
    f32 hover_accel_x; /* 0x038 */
    f32 hover_lift;    /* 0x03C */
    f32 hover_accel_y; /* 0x040 */
    u8 pad_44[0x04];   /* 0x044 */
    f32 hover_vel_x;   /* 0x048 */
    f32 hover_vel_y;   /* 0x04C */
    u8 pad_50[0xE0];   /* 0x050 */
    f32 *target_pos;   /* 0x130 */
} MapBeholderHoverCtrl;

void map_zone_b_spawn_jump_fx_b(MapZoneBPursueCtrl *ctrl, MapZoneBActor *actor, s32 bone_state);
void map_zone_b_action_pursue_b(MapZoneBPursueCtrl *ctrl, MapZoneBActor *actor);
void map_zone_b_cleanup_b(MapZoneBPursueCtrl *ctrl, MapZoneBActor *actor);
void map_enemy_strafe_pursue(MapEnemyStrafeCtrl *ctrl, MapEnemyStrafeActor *actor);
void map_step_wrapped_deg_angle(f32 *angle_out, f32 *rate_in, f32 max_deg);
void map_beholder_hover_steer(MapBeholderHoverCtrl *ctrl, void *actor);
void map_lurker_action_watch(MapBehavCtrl *ctrl, MapBehavActor *actor);
void map_lurker_action_strafe(MapBehavCtrl *ctrl, MapBehavActor *actor);

extern s32 map_zone_b_jump_fx_bone_states[];
extern f32 map_zone_b_swoop_reentry_frames;
extern f32 map_zone_b_pursue_init_speed;
extern f32 map_zone_b_pursue_lunge_speed;
extern f32 map_zone_b_pursue_glide_drag;
extern f32 map_zone_b_pursue_brake_drag;
extern f32 map_enemy_strafe_orbit_radius;
extern f32 map_enemy_strafe_check_tick_a;
extern f32 map_enemy_strafe_check_tick_b;
extern f32 map_enemy_strafe_evade_chance;
extern f32 map_lurker_strafe_speed;
extern f32 map_lurker_retreat_speed;

extern s32 enemy_check_strafe_input(void *ctrl);
extern void enemy_flip_orbit_dir(void *ctrl);
extern void enemy_leap_pursue(void *ctrl, void *actor);
extern void enemy_set_orbit_dir(void *ctrl, f32 dir);
extern s32 enemy_update_strafe_approach(void *ctrl);
extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern void entity_act_c_step_ctrl(void *ctrl, void *actor);
extern s32 entity_act_d_rand_percent(void);
extern u32 entity_act_h_project_fixed4_check_z(s32 *screen_out, f32 *world_pos);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern void entity_actor_move_strafe(void *actor, f32 strafe_speed, f32 forward_speed);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_ctrl_abs_yaw_diff_to_target(void *ctrl);
extern f32 entity_ctrl_add_forward_xz_vel(void *ctrl, f32 speed, f32 max_speed);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern void *entity_ctrl_spawn_local_effect(void *ctrl, u16 effect_id, s32 flag, f32 *local_pos, f32 *rot);
extern s32 entity_lerp_actor_yaw(void *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern f32 entity_calc_anchor_strafe_sign(void *ctrl, s32 clamp_mode);
extern s32 entity_w31_d_call_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_move_local_velocity(void *ctrl, f32 *local_delta, f32 max_speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_scale_velocity_and_move(void *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern f32 entity_w36_h_anchor_side_sign(void *ctrl);
extern void *entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out_pos, void *ctrl, f32 *target_pos);
extern s32 entity_w47_d_project_check_bounds(f32 *world_pos, s32 half_w, s32 half_h);
extern void entity_world_to_actor_local_neg_xz(f32 *out_local, void *actor, f32 *world_pos);
extern void map_lurker_action_ready_spit(void *ctrl, void *actor);
extern void map_stalker_alloc_voice(void *ctrl);
extern f32 map_w46_a_strafe_orbit_step(void *ctrl, f32 max_dist);

#endif
