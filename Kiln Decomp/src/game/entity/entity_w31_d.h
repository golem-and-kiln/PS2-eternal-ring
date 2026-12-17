/* Entity movement velocity, turning, aim basis, angle clamping, and step handler helpers. */
#ifndef ER_ENTITY_ENTITY_W31_D_H
#define ER_ENTITY_ENTITY_W31_D_H

#include "common.h"
#include <libvu0.h>

typedef struct EntityW31DCtrl EntityW31DCtrl;

typedef void (*EntityW31DStepFn)(EntityW31DCtrl *ctrl, void *actor);

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} EntityW31DActor;

struct EntityW31DCtrl {
    EntityW31DActor *actor;   /* 0x000 */
    u8 pad_04[0x8C];          /* 0x004 */
    f32 velocity[4];          /* 0x090 */
    u8 pad_A0[0x18];          /* 0x0A0 */
    EntityW31DStepFn step_fn; /* 0x0B8 */
    u8 pad_BC[0x74];          /* 0x0BC */
    f32 *target_pos;          /* 0x130 */
};

typedef struct {
    f32 pitch_min; /* 0x00 */
    f32 pitch_max; /* 0x04 */
    f32 yaw_min;   /* 0x08 */
    f32 yaw_max;   /* 0x0C */
} EntityW31DAimLimits;

f32 entity_w31_d_move_local_velocity(EntityW31DCtrl *ctrl, f32 *local_delta, f32 max_speed);
f32 entity_w31_d_move_forward_xz_velocity(EntityW31DCtrl *ctrl, f32 speed, f32 max_speed);
f32 entity_w31_d_move_strafe_xz_velocity(EntityW31DCtrl *ctrl, f32 strafe_speed, f32 forward_speed, f32 max_speed);
f32 entity_w31_d_scale_velocity_and_move(EntityW31DCtrl *ctrl, f32 scale);
f32 entity_w31_d_scale_xz_velocity_and_move(EntityW31DCtrl *ctrl, f32 scale);
f32 entity_w31_d_abs_turn_toward_pos(EntityW31DCtrl *ctrl, f32 *target_pos, f32 turn_rate);
f32 entity_w31_d_turn_toward_target(EntityW31DCtrl *ctrl, f32 turn_rate);
f32 entity_w31_d_abs_turn_toward_target(EntityW31DCtrl *ctrl, f32 turn_rate);
void entity_w31_d_build_aim_basis(sceVu0FMATRIX out_basis, void *parent_bone, f32 *local_offset, f32 *target_pos, EntityW31DAimLimits *limits);
f32 entity_w31_d_wrap_and_clamp_angle(f32 *angle_ptr, f32 min_angle, f32 max_angle);
s32 entity_w31_d_call_step_handler(EntityW31DCtrl *ctrl, EntityW31DStepFn handler);
s32 entity_w31_d_queue_step_handler(EntityW31DCtrl *ctrl, EntityW31DStepFn handler);
EntityW31DStepFn entity_w31_d_pick_step_handler(EntityW31DCtrl *ctrl, s32 chance, EntityW31DStepFn handler_a, EntityW31DStepFn handler_b);
EntityW31DStepFn entity_w31_d_get_step_handler(EntityW31DCtrl *ctrl);

extern sceVu0FVECTOR entity_unit_up_vec;

#endif
