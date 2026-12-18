/* Sentry scout and colossus entity controllers, attacks, and bone kinematics. */
#ifndef ER_COLLISION_COLLISION_OPS_H
#define ER_COLLISION_COLLISION_OPS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    u8 pad00[0x90]; /* 0x00 */
    f32 pos[4]; /* 0x90 */
} SentryScoutActor;

typedef struct SentryMasterCtrl SentryMasterCtrl;
typedef void (*SentryMasterFn)(SentryMasterCtrl *master, void *target);

struct SentryMasterCtrl {
    SentryScoutActor *actor; /* 0x00 */
    u8 pad04[0x60]; /* 0x04 */
    s16 health; /* 0x64 */
    u16 hit_count; /* 0x66 */
    u8 pad68[0x60]; /* 0x68 */
    SentryMasterFn on_alert; /* 0xC8 */
    SentryMasterFn on_death; /* 0xCC */
};

typedef struct SentryScoutCtrl SentryScoutCtrl;
typedef void (*SentryScoutFn)(SentryScoutCtrl *ctrl, void *target);

struct SentryScoutCtrl {
    SentryScoutActor *actor; /* 0x00 */
    u16 slot_type; /* 0x04 */
    u8 pad06[0x09]; /* 0x06 */
    s8 track_target; /* 0x0F */
    u8 pad10[0x1C]; /* 0x10 */
    s32 cooldown; /* 0x2C */
    u8 pad30[0x10]; /* 0x30 */
    SentryScoutFn on_attack; /* 0x40 */
    SentryScoutFn on_defend; /* 0x44 */
    f32 vel_x; /* 0x48 */
    f32 vel_z; /* 0x4C */
    u8 pad50[0x1C]; /* 0x50 */
    s16 step_timer; /* 0x6C */
    s16 step_state; /* 0x6E */
    u8 pad70[0x04]; /* 0x70 */
    u16 wait_timer; /* 0x74 */
    u8 pad76[0x1A]; /* 0x76 */
    f32 push_x; /* 0x90 */
    u8 pad94[0x04]; /* 0x94 */
    f32 push_z; /* 0x98 */
    u8 pad9C[0x50]; /* 0x9C */
    SentryMasterCtrl *master; /* 0xEC */
};

typedef struct {
    f32 mat[4][4]; /* 0x00 */
    f32 local_pos[4]; /* 0x40 */
    f32 bone_euler[4]; /* 0x50 */
    u8 pad60[0x28]; /* 0x60 */
    u8 visible; /* 0x88 */
    u8 pad89[3]; /* 0x89 */
    u16 state_id; /* 0x8C */
    u8 pad8E[0x12]; /* 0x8E */
} ColossusBone;

typedef struct {
    ColossusBone bones[16];
} ColossusModel;

typedef struct {
    u8 pad00[0x90]; /* 0x00 */
    f32 pos[4]; /* 0x90 */
    f32 rot[4]; /* 0xA0 */
    u8 padB0[0x30]; /* 0xB0 */
    ColossusModel *model; /* 0xE0 */
    u8 padE4[0x63]; /* 0xE4 */
    u8 state_flags; /* 0x147 */
} ColossusActor;

typedef struct ColossusCtrl ColossusCtrl;
typedef void (*ColossusActionFn)(ColossusCtrl *ctrl, ColossusActor *actor);

struct ColossusCtrl {
    ColossusActor *actor; /* 0x00 */
    u8 pad04[4]; /* 0x04 */
    s8 hit_flag; /* 0x08 */
    u8 pad09[7]; /* 0x09 */
    s32 action_timer; /* 0x10 */
    s32 shot_timer; /* 0x14 */
    u8 pad18[0x0C]; /* 0x18 */
    s32 work_timer; /* 0x24 */
    s32 fx_timer_b; /* 0x28 */
    s32 fx_timer_a; /* 0x2C */
    f32 aim_yaw; /* 0x30 */
    u8 pad34[0x14]; /* 0x34 */
    f32 vel_x; /* 0x48 */
    f32 vel_z; /* 0x4C */
    u8 pad50[0x1C]; /* 0x50 */
    s16 step_timer; /* 0x6C */
    s16 step_state; /* 0x6E */
    u8 pad70[4]; /* 0x70 */
    u16 wait_timer; /* 0x74 */
    u8 pad76[0x4A]; /* 0x76 */
    ColossusActionFn on_update; /* 0xC0 */
    ColossusActionFn on_push_a; /* 0xC4 */
    ColossusActionFn on_push_b; /* 0xC8 */
    ColossusActionFn on_death; /* 0xCC */
    u8 padD0[0x10]; /* 0xD0 */
    void (*on_die_fx)(void); /* 0xE0 */
    u8 padE4[0x14]; /* 0xE4 */
    void (*on_wake)(ColossusCtrl *ctrl); /* 0xF8 */
    u8 padFC[0x34]; /* 0xFC */
    f32 *target_pos; /* 0x130 */
};

void sentry_scout_idle(SentryScoutCtrl *ctrl);
void sentry_scout_attack_a(SentryScoutCtrl *ctrl, SentryScoutActor *actor);
void sentry_scout_attack_b(SentryScoutCtrl *ctrl);
void sentry_scout_wait(SentryScoutCtrl *ctrl);
void sentry_scout_update(SentryScoutCtrl *ctrl, void *target);
void sentry_scout_on_death(SentryScoutCtrl *ctrl, void *target);
void sentry_scout_set_cooldown(SentryScoutCtrl *ctrl, s32 min_val, s32 max_val);
s32 sentry_scout_cooldown_ready(SentryScoutCtrl *ctrl);

void colossus_idle_sleep(ColossusCtrl *ctrl);
void colossus_walk_alert(ColossusCtrl *ctrl);
void colossus_patrol_step(ColossusCtrl *ctrl, ColossusActor *actor);
void colossus_select_attack(ColossusCtrl *ctrl, ColossusActor *actor);
void colossus_hover_track(ColossusCtrl *ctrl);
void colossus_update(ColossusCtrl *ctrl, ColossusActor *actor);
void colossus_on_die_fx(void);
void colossus_on_push(ColossusCtrl *ctrl, ColossusActor *actor);
void colossus_on_wake(ColossusCtrl *ctrl);
void colossus_on_death(ColossusCtrl *ctrl, ColossusActor *actor);
void colossus_set_core_visible(ColossusActor *actor, s32 hidden);
void colossus_aim_core_bone(ColossusActor *actor, f32 yaw);
void colossus_update_bone_fx(ColossusCtrl *ctrl, ColossusActor *actor);

extern f32 sentry_scout_attack_a_chance;
extern f32 sentry_scout_vel_damping;
extern sceVu0FMATRIX identity_matrix;
extern f32 colossus_bone_fx_offset_a[4];
extern f32 colossus_bone_fx_offset_b[4];

#endif
