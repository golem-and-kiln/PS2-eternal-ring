/* Bone FX release, hover entity callbacks, sentinel beacon, and guardian steps. */
#ifndef ER_COLLISION_COLLISION_AI_H
#define ER_COLLISION_COLLISION_AI_H

#include "common.h"

typedef struct {
    u8 pad00[0x10];
    s32 remove_flag;
    u8 pad14[0x3C];
    f32 pos[4];
} BoneFxHandle;

typedef struct {
    f32 mat[4][4];
    u8 pad40[0x10];
    f32 euler[4];
    u8 pad60[0x40];
} BoneFxBone;

typedef struct {
    BoneFxBone bones[16];
} BoneFxModel;

typedef struct {
    u8 pad00[0x90];
    f32 pos[4];
    f32 rot[4];
    u8 padB0[0x30];
    BoneFxModel *model;
    u8 padE4[0x4C];
    f32 engage_range;
} HoverActor;

typedef struct {
    HoverActor *actor;
    u8 pad04[0x20];
    BoneFxHandle *primary_fx[3];
    u8 pad30[0x18];
    BoneFxHandle *aux_fx[2];
} BoneFxSetCtrl;

typedef struct HoverEntityCtrl HoverEntityCtrl;
typedef struct SentinelBeaconCtrl SentinelBeaconCtrl;
typedef void (*HoverEntityActionFn)(HoverEntityCtrl *ctrl, HoverActor *actor);

struct HoverEntityCtrl {
    HoverActor *actor;
    u8 pad04[0x03];
    u8 active;
    u8 pad08[0x24];
    BoneFxHandle *trail_fx;
    f32 rise_vel;
    u8 pad34[0x0C];
    f32 pitch;
    f32 roll;
    u8 pad48[0x04];
    f32 move_speed;
    u8 pad50[0x08];
    u64 state_bits;
    u8 pad60[0x0E];
    s16 step_state;
    u8 pad70[0x20];
    f32 push_vel[4];
    u8 padA0[0x2C];
    HoverEntityActionFn on_death;
    u8 padD0[0x18];
    SentinelBeaconCtrl *beacon;
    u8 padEC[0x44];
    f32 *target_pos;
};

struct SentinelBeaconCtrl {
    HoverActor *actor;
    u8 pad04[0x7C];
    f32 spawn_pos[4];
    u8 pad90[0x38];
    void (*on_push_b)(SentinelBeaconCtrl *ctrl);
    void (*on_death)(SentinelBeaconCtrl *ctrl, HoverActor *actor);
    u8 padD0[0x1C];
    HoverEntityCtrl *linked;
    u8 padF0[0x40];
    f32 *target_pos;
};

typedef struct {
    HoverActor *actor;
    u8 pad04[0x09];
    u8 mode_flag;
} GuardianEntityCtrl;

void bone_fx_release_all(BoneFxSetCtrl *ctrl);
void bone_fx_release(BoneFxHandle **handle_ptr);

void hover_entity_update(HoverEntityCtrl *ctrl, HoverActor *actor);
void hover_entity_free_voice(HoverEntityCtrl *ctrl);
void hover_entity_on_hit(HoverEntityCtrl *ctrl, HoverActor *actor);
void hover_entity_on_alert_rise(HoverEntityCtrl *ctrl, HoverActor *actor);
void hover_entity_on_death(HoverEntityCtrl *ctrl, HoverActor *actor);
s32 hover_entity_beacon_alerted(HoverEntityCtrl *ctrl);
f32 hover_entity_apply_velocity(HoverEntityCtrl *ctrl, HoverActor *actor);
void hover_entity_release_trail_fx(HoverEntityCtrl *ctrl);

void sentinel_beacon_idle(void);
void sentinel_beacon_update(SentinelBeaconCtrl *ctrl, HoverActor *actor);
s32 sentinel_beacon_linked_active(SentinelBeaconCtrl *ctrl);

void guardian_entity_step(GuardianEntityCtrl *ctrl);
void guardian_entity_enter_a(void *ctrl);
void guardian_entity_enter_b(void *ctrl);

extern f32 hover_entity_speed_decay;

#endif
