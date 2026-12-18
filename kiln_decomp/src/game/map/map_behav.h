/* Map creature behavior state machines (beholder, sentry, lurker). */
#ifndef ER_MAP_MAP_BEHAV_H
#define ER_MAP_MAP_BEHAV_H

#include "common.h"

typedef struct {
    f32 mat[4][4];
    u8 pad_40[0x10];
    f32 rot[4];
    u8 pad_60[0x2C];
    u16 state_id;
    u8 pad_8E[0x12];
} MapBehavBone;

typedef struct {
    MapBehavBone bones[32];
} MapBehavModel;

typedef struct {
    u8 pad_00[0x20];
    f32 base_scale[4];
} MapBehavInfo;

typedef struct {
    u8 pad_00[0x90];
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    u8 pad_C0[0x20];
    MapBehavModel *model;
    u8 pad_E4[0x18];
    MapBehavInfo *info;
    u8 pad_100[0x2C];
    f32 voice_range;
    f32 move_speed;
} MapBehavActor;

typedef struct {
    MapBehavActor *actor;
    u8 pad_04[0x04];
    s8 hit_flag;
    u8 pad_09[0x07];
    s32 turn_step;
    s32 turn_alt_step;
    u8 pad_18[0x18];
    f32 target_yaw;
    u8 pad_34[0x04];
    f32 hover_accel_x;
    f32 hover_lift;
    f32 hover_accel_y;
    f32 hover_turn_limit;
    f32 hover_vel_x;
    f32 hover_vel_y;
    u8 pad_50[0x0A];
    u8 state_flags;
    u8 pad_5B[0x11];
    s16 step_timer;
    s16 step_state;
    u8 pad_70[0x04];
    s16 sub_state;
    u8 pad_76[0x4A];
    void *on_cleanup;
    void *on_hit_a;
    void *on_hit_b;
    void *on_die;
    u8 pad_D0[0x28];
    void *on_extra;
    u8 pad_FC[0x34];
    f32 *target_pos;
} MapBehavCtrl;

void map_beholder_update_eye(MapBehavCtrl *ctrl, MapBehavActor *actor);
void map_beholder_on_hit(MapBehavCtrl *ctrl);
void map_beholder_on_extra(MapBehavCtrl *ctrl);
void map_beholder_set_hover_params(MapBehavCtrl *ctrl, f32 accel_x, f32 lift, f32 accel_y, f32 turn_limit);
void map_beholder_spawn_beam(MapBehavCtrl *ctrl, MapBehavActor *actor, s32 play_sfx);
void map_beholder_set_voice(MapBehavCtrl *ctrl, s32 slot, f32 volume);

void map_sentry_action_idle(MapBehavCtrl *ctrl);
void map_sentry_action_turn(MapBehavCtrl *ctrl, MapBehavActor *actor);
void map_sentry_cleanup(MapBehavCtrl *ctrl, MapBehavActor *actor);
void map_sentry_on_hit(MapBehavCtrl *ctrl);
void map_sentry_on_die(MapBehavCtrl *ctrl, void *target);

void map_lurker_init(MapBehavCtrl *ctrl);
void map_lurker_action_idle(MapBehavCtrl *ctrl);
void map_lurker_action_alert(MapBehavCtrl *ctrl, MapBehavActor *actor);
void map_lurker_action_step(MapBehavCtrl *ctrl, MapBehavActor *actor);
void map_lurker_action_attack(MapBehavCtrl *ctrl, MapBehavActor *actor);
void map_lurker_cleanup(MapBehavCtrl *ctrl);
void map_lurker_on_hit(MapBehavCtrl *ctrl);
void map_lurker_on_extra(MapBehavCtrl *ctrl);
void map_lurker_on_die(MapBehavCtrl *ctrl, void *target);

extern f32 map_beholder_hit_jitter_base;
extern f32 map_beholder_hit_vel_jitter;
extern f32 map_beholder_hit_vel_decay;
extern u8 map_beholder_beam_bone_offset[];
#endif
