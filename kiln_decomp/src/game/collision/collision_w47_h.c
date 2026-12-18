/* Flying enemy dive attack step handler (0x0013E410 - 0x0013E677). */
#include "common.h"
#include <math.h>
#include "math/vu0.h"
#include "collision/collision_w47_h.h"

extern void collision_act_a_steer_approach(void *ctrl, void *actor);
extern void effect_set_origin(void *ctrl, f32 *pos);
extern f32 entity_ctrl_add_forward_xz_vel(void *ctrl, f32 speed, f32 max_speed);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_scale_velocity_and_move(void *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern void core_test_swept_cylinder_hit(f32 *start_pos, f32 *end_pos, f32 *dir, f32 radius, f32 height, f32 speed);
extern s16 entity_apply_actor_spell_damage(void *slot, s32 mode);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern void collision_flyer_chase_step(void *ctrl, void *actor);

void collision_w47_h_flyer_attack(CollisionW47HCtrl *ctrl, CollisionW47HActor *actor) {
    f32 hit_start[4];
    f32 hit_end[4];
    f32 hit_dir[4];
    f32 *ctrl_pos;
    f32 speed;

    switch (ctrl->step_state) {
    case 0:
        ctrl->anim_id = 0;
        effect_set_origin(ctrl, actor->pos);
        ctrl->step_state++;
        break;
    case 1:
        collision_act_a_steer_approach(ctrl, actor);
        entity_w31_d_turn_toward_target(ctrl, 1.0f);
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x3C, 0, 0.1f) != 0) {
            ctrl->step_timer = 0;
            entity_ctrl_add_forward_xz_vel(ctrl, -10.0f, 10000.0f);
            ctrl->step_state++;
        }
        break;
    case 2:
        entity_ctrl_add_forward_xz_vel(ctrl, 1.0f, 10000.0f);
        if (ctrl->step_timer >= 0x1F) {
            entity_play_sfx_channel_default(ctrl, 3);
            entity_w44_e_set_forward_velocity(ctrl, flyer_attack_dash_speed);
            ctrl->step_state++;
        }
        break;
    case 3:
        if (entity_w31_d_scale_velocity_and_move(ctrl, flyer_attack_speed_decay) <= flyer_attack_stop_speed) {
            entity_w31_d_queue_step_handler(ctrl, collision_flyer_chase_step);
        }
        if (ctrl->anim_id == 0) {
            ctrl_pos = ctrl->velocity;
            Vector_Copy(hit_start, ctrl->target_pos);
            hit_start[1] = player_render_work.eye_height;
            Vector_Subtract(hit_end, actor->pos, ctrl_pos);
            hit_end[1] += 30.0f;
            Vector_Normalize(hit_dir, ctrl_pos);
            speed = sqrtf((ctrl->velocity[0] * ctrl->velocity[0]) +
                          (ctrl->velocity[1] * ctrl->velocity[1]) +
                          (ctrl->velocity[2] * ctrl->velocity[2]));
            core_test_swept_cylinder_hit(hit_start, hit_end, hit_dir, player_render_work.radius, player_render_work.height, speed);
            if (COLLISION_W47_H_COLLISION->hit != 0) {
                entity_apply_actor_spell_damage(ctrl, 0);
                ctrl->anim_id = 1;
            }
        }
        break;
    }
}
