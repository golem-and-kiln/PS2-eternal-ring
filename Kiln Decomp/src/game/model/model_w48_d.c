/* Model charge attack state handler (0x001361B0 - 0x001363BF). */
#include "common.h"
#include "model/model_w48_d.h"

extern s32 entity_act_c_blend_or_play(ModelW48DCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
// match: entity_ops.h omits trailing f32 volume parameter passed implicitly in $f12
extern u8 entity_alloc_voice(ModelW48DCtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern f32 entity_ctrl_abs_yaw_diff_to_target(ModelW48DCtrl *ctrl);
extern f32 entity_ctrl_dist_xz_to_target(ModelW48DCtrl *ctrl);
extern void entity_free_voice(ModelW48DCtrl *ctrl, s32 stop_flag);
extern void *entity_spawn_effect_simple(s8 effect_id, f32 *pos, f32 *rot);
extern f32 entity_w31_d_move_forward_xz_velocity(ModelW48DCtrl *ctrl, f32 speed, f32 max_speed);
extern s32 entity_w31_d_queue_step_handler(ModelW48DCtrl *ctrl, void *handler);
extern f32 entity_w31_d_scale_velocity_and_move(ModelW48DCtrl *ctrl, f32 scale);
extern void entity_w44_e_set_forward_velocity(ModelW48DCtrl *ctrl, f32 speed);
extern s32 effect_is_within_arena(f32 *pos);
// match: s32 return preserves caller register allocation ($v1)
extern s32 entity_apply_actor_spell_damage(ModelW48DCtrl *ctrl, s32 mode);
extern void *shockwave_spawn(s32 kind, f32 *pos, f32 *rot, s32 param, f32 scale_a, f32 scale_b);
extern void model_combat_idle(ModelW48DCtrl *ctrl);

void model_w48_d_charge_attack(ModelW48DCtrl *ctrl, ModelW48DActor *target) {
    f32 *effect_pos;

    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_move_forward_xz_velocity(ctrl, 0.4f, 2.0f);
        if (entity_act_c_blend_or_play(ctrl, 1, 0x10, ctrl->step_timer, 0x3C, 0.05f, 0) != 0) {
            ctrl->hit_flag = 0;
            ctrl->turn_steps = 0;
            entity_w44_e_set_forward_velocity(ctrl, model_charge_attack_speed);
            entity_alloc_voice(ctrl, 3, 0x7F, target->pos, model_charge_voice_range);
            ctrl->step_state += 1;
        }
        break;
    case 1:
        entity_act_c_blend_or_play(ctrl, 0, 0x11, ctrl->step_timer, 4, 0.2f, 0);
        ctrl->turn_steps -= 1;
        if (ctrl->turn_steps < 0) {
            if ((entity_ctrl_dist_xz_to_target(ctrl) <= (target->reach + player_hit_radius[0] + 5.0f)) &&
                (entity_ctrl_abs_yaw_diff_to_target(ctrl) <= 1.2217305898666382f)) {
                if (ctrl->hit_flag == 0) {
                    entity_apply_actor_spell_damage(ctrl, 3);
                    ctrl->turn_steps = 0xC;
                } else {
                    entity_apply_actor_spell_damage(ctrl, 4);
                    ctrl->turn_steps = 6;
                }
                shockwave_spawn(0, target->pos, target->rot, 0x1E, 30.0f, 1024.0f);
                ctrl->hit_flag += 1;
            }
        }
        if (entity_w31_d_scale_velocity_and_move(ctrl, model_charge_attack_vel_decay) <= model_charge_stop_speed) {
            entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
            entity_free_voice(ctrl, 1);
        }
        if ((ctrl->step_timer & 7) == 0) {
            effect_pos = target->pos;
            if (effect_is_within_arena(effect_pos) != 0) {
                entity_spawn_effect_simple(0x19, effect_pos, target->rot);
            }
        }
        break;
    }
}
