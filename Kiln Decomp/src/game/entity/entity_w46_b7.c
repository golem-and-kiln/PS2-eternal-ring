/* Combat face target step handler (0x00135378 - 0x00135540). */
#include "common.h"
#include "entity/entity_w46_b.h"

void entity_w46_b_combat_face_target(EntityW46BCtrl *ctrl, EntityW46BActor *actor) {
    f32 anim_speed;
    f32 yaw_diff;
    f32 start_yaw;
    f64 abs_diff;

    switch (ctrl->step_state) {
    case 0:
        if (((entity_w47_d_clamp_pos_radius(0, ctrl, ctrl->target_pos) == 0) ?
             entity_w41_b_set_band_step_handler(ctrl, player_combat_approach, entity_w37_e_combat_advance,
                                                entity_w37_e_combat_advance, entity_w37_e_combat_advance, NULL) :
             entity_w41_b_set_band_step_handler(ctrl, player_combat_approach, NULL, NULL, NULL, NULL)) != NULL) {
            return;
        }
        anim_speed = 0.1f;
        entity_act_c_try_play_anim(ctrl, 1, 0, anim_speed, 1);
        entity_act_c_try_play_anim(ctrl, 0, 0, anim_speed, 1);
        yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
        abs_diff = (f64)yaw_diff;
        if (abs_diff < 0.0) {
            abs_diff = -abs_diff;
        }
        if (abs_diff >= (f64)((10.0f * PI) / 180.0f)) {
            start_yaw = actor->rot[1];
            ctrl->turn_yaw_diff = yaw_diff;
            ctrl->step_state++;
            ctrl->turn_start_yaw = start_yaw;
            ctrl->step_timer = 0;
        } else if (player_combat_flag[0] != 0) {
            entity_w31_d_queue_step_handler(ctrl, entity_w48_i_player_alert_blend);
        }
        break;
    case 1:
        entity_act_c_blend_or_play(ctrl, 0, 0xC, ctrl->step_timer, 6, 0.3f, 0);
        if (entity_lerp_actor_yaw(ctrl, ctrl->turn_start_yaw, ctrl->turn_yaw_diff, ctrl->step_timer, 0x14) != 0) {
            ctrl->step_state = 0;
            ctrl->step_timer = 0;
        }
        break;
    }
}
