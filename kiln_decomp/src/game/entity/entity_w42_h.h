/* Wing-boss distance-band action selection dispatch. */
#ifndef ER_ENTITY_ENTITY_W42_H_H
#define ER_ENTITY_ENTITY_W42_H_H

#include "common.h"
#include <stdlib.h>

typedef struct EntityW42HCtrl EntityW42HCtrl;
typedef struct EntityW42HActor EntityW42HActor;

extern s32 entity_ctrl_get_target_band(EntityW42HCtrl *ctrl);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b6b0(EntityW42HCtrl *ctrl, s32 anim_id, s32 blend, f32 speed);
extern s32 entity_w31_d_queue_step_handler(EntityW42HCtrl *ctrl, void *handler);

extern void entity_act_f_idle_turn(EntityW42HCtrl *ctrl, EntityW42HActor *actor);
extern void entity_act_f_select_next(EntityW42HCtrl *ctrl, EntityW42HActor *actor);
extern void entity_act_f_strafe_circle(EntityW42HCtrl *ctrl, EntityW42HActor *actor);
extern void entity_act_f_dash_attack(EntityW42HCtrl *ctrl, EntityW42HActor *actor);
extern void entity_wing_jump_attack(EntityW42HCtrl *ctrl, EntityW42HActor *actor);

void entity_w42_h_select_band_action(EntityW42HCtrl *ctrl);

#endif
