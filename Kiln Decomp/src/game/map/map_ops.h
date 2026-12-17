/* Map creature AI state machines and locomotion helpers. */
#ifndef ER_MAP_MAP_OPS_H
#define ER_MAP_MAP_OPS_H

#include "common.h"

typedef struct {
    f32 mat[4][4];
    u8 pad_40[0x4C];
    u16 state_id;
    u8 pad_8E[0x12];
} MapEntityBone;

typedef struct {
    MapEntityBone bones[41];
} MapEntityModel;

typedef struct {
    u8 pad_00[0x90];
    f32 pos[4];
    f32 rot[4];
    u8 pad_B0[0x30];
    MapEntityModel *model;
    u8 pad_E4[0x48];
    f32 turn_speed;
} MapEntityActor;

typedef struct {
    MapEntityActor *actor;
    u8 pad_04[4];
    s8 hit_flag_a;
    s8 hit_flag_b;
    u8 pad_0A[4];
    s8 phase;
    s8 alt_flag;
    s32 submerge_timer;
    u8 pad_14[0x14];
    s32 swim_step;
    s32 swim_timer;
    f32 target_yaw;
    s32 turn_flag;
    u8 pad_38[0x28];
    u8 hit_mode;
    u8 pad_61[0x0B];
    s16 step_timer;
    s16 step_state;
    union {
        u64 flags;
        struct {
            s32 flags_low;
            s16 wait_limit;
        } wait;
    } mode;
    u8 pad_78[0x48];
    void *on_cleanup;
    void *on_hit_a;
    void *on_hit_b;
    void *on_die;
    u8 pad_D0[0x60];
    s32 target_kind;
    u8 pad_134[0x22];
    s8 move_slot;
} MapEntityCtrl;

void map_stalker_alloc_voice(MapEntityCtrl *ctrl);
void map_stalker_action_init(MapEntityCtrl *ctrl, MapEntityActor *actor);
void map_stalker_action_emerge(MapEntityCtrl *ctrl, MapEntityActor *actor);
void map_stalker_action_chase(MapEntityCtrl *ctrl, MapEntityActor *actor);
void map_stalker_action_wait(MapEntityCtrl *ctrl, MapEntityActor *actor);
void map_stalker_cleanup(MapEntityCtrl *ctrl);
void map_stalker_on_hit(MapEntityCtrl *ctrl);
void map_stalker_on_die(MapEntityCtrl *ctrl, s32 param);
void map_stalker_action_submerge(MapEntityCtrl *ctrl, MapEntityActor *actor);
void map_stalker_set_phase(MapEntityCtrl *ctrl, s8 phase);
s8 map_stalker_get_phase(MapEntityCtrl *ctrl);
void map_stalker_reset_swim(MapEntityCtrl *ctrl);

void map_guardian_action_idle(MapEntityCtrl *ctrl);
void map_guardian_branch_lunge(MapEntityCtrl *ctrl);
void map_guardian_branch_approach(MapEntityCtrl *ctrl);
void map_guardian_branch_patrol(MapEntityCtrl *ctrl);
void map_guardian_branch_guard(MapEntityCtrl *ctrl);
void map_guardian_action_approach(MapEntityCtrl *ctrl, MapEntityActor *actor);
void map_guardian_action_lunge(MapEntityCtrl *ctrl, MapEntityActor *actor);
void map_guardian_cleanup(MapEntityCtrl *ctrl);
void map_guardian_on_hit(MapEntityCtrl *ctrl);
s32 map_guardian_check_transitions(MapEntityCtrl *ctrl);
void map_guardian_play_idle(MapEntityCtrl *ctrl);
s32 map_guardian_check_wait(MapEntityCtrl *ctrl);

extern f32 map_stalker_hit_submerge_chance;
extern f32 map_stalker_submerge_chance_normal;
extern s16 player_status_timer_c[];
extern f32 map_guardian_lunge_accel_2;
extern f32 map_guardian_lunge_accel;
extern f32 map_guardian_lunge_max_speed;
extern f32 map_guardian_lunge_vel_decay;
extern f32 map_guardian_lunge_stop_speed;

#endif
