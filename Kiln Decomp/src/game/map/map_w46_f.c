/* Map W46 F flyer patrol and swoop transition handler (0x00146598 - 0x00146883). */
#include "common.h"
#include "map/map_w46_f.h"

extern f32 entity_act_h_rand_signed_range_f32(f32 min_val, f32 max_val);
extern void entity_actor_move_forward(MapW46FActor *actor, f32 speed);
extern f32 entity_actor_yaw_turn_step(MapW46FActor *actor, f32 *target_pos, f32 step);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(MapW46FCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void *entity_w31_d_get_step_handler(MapW46FCtrl *ctrl);
extern s32 entity_w31_d_queue_step_handler(MapW46FCtrl *ctrl, void *handler);
extern void *entity_w41_b_set_band_step_handler(MapW46FCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out, MapW46FCtrl *ctrl, f32 *pos);

extern void map_zone_b_action_pursue_b(void *ctrl, void *actor);
extern void map_zone_b_action_attack_b(void *ctrl, void *actor);
extern void map_zone_b_action_idle_b(void *ctrl);
extern void map_zone_b_action_swoop_b(void *ctrl, void *actor);

void map_w46_f_patrol_swoop(MapW46FCtrl *ctrl, MapW46FActor *actor) {
    f32 turn_rate;
    f32 max_rate;
    f32 min_rate;

    entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xF, 1, 0.2f);
    if (ctrl->step_timer >= 0x1F) {
        if (entity_w41_b_set_band_step_handler(ctrl, map_zone_b_action_swoop_b, map_zone_b_action_swoop_b, map_zone_b_action_pursue_b, map_zone_b_action_attack_b, NULL) != NULL) {
            if (entity_w31_d_get_step_handler(ctrl) == map_zone_b_action_pursue_b) {
                entity_play_sfx_channel_default(ctrl, 3);
            }
            return;
        }
    }
    if (ctrl->step_state == 0) {
        ctrl->action_timer = entity_rand_range(0x78, 0x12C);
        ctrl->move_rate = entity_act_h_rand_signed_range_f32((map_patrol_min_turn_deg * PI) / 180.0f, (map_swoop_patrol_turn_max_deg * PI) / 180.0f);
        ctrl->step_state += 1;
    }
    if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
        turn_rate = ctrl->move_rate + entity_actor_yaw_turn_step(actor, ctrl->home_pos, (map_zone_b_swoop_home_turn_deg * PI) / 180.0f);
        max_rate = (map_swoop_patrol_turn_max_deg * PI) / 180.0f;
        ctrl->move_rate = turn_rate;
        turn_rate = (turn_rate < -max_rate) ? -max_rate : ((turn_rate > max_rate) ? max_rate : turn_rate);
        ctrl->move_rate = turn_rate;
    } else {
        min_rate = (map_patrol_min_turn_deg * PI) / 180.0f;
        turn_rate = ctrl->move_rate * map_w46_f_swoop_turn_decay;
        ctrl->move_rate = turn_rate;
        if (turn_rate >= min_rate) {
            max_rate = turn_rate;
        } else if (turn_rate <= -min_rate) {
            max_rate = turn_rate;
        } else {
            max_rate = (turn_rate < 0.0f) ? -min_rate : min_rate;
        }
        ctrl->move_rate = max_rate;
    }
    actor->rot[1] += ctrl->move_rate;
    while (actor->rot[1] > PI) {
        actor->rot[1] -= TWO_PI;
    }
    while (actor->rot[1] < -PI) {
        actor->rot[1] += TWO_PI;
    }
    entity_actor_move_forward(actor, map_zone_b_swoop_forward_speed);
    if (--ctrl->action_timer < 0) {
        entity_w31_d_queue_step_handler(ctrl, map_zone_b_action_idle_b);
    }
}
