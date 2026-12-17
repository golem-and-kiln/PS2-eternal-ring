/* Map lurker spit attack behavior (0x0014A708 - 0x0014A87C). */
#include "common.h"
#include "map/map_w49_d.h"

// match: speed precedes unused flag in retail argument evaluation order
extern s32 entity_act_c_blend_or_play(MapW49DCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(MapW49DActor *actor, s32 channel, s32 anim_id);
extern void entity_free_voice(MapW49DCtrl *ctrl, s32 stop_flag);
extern f32 entity_w31_d_turn_toward_target(MapW49DCtrl *ctrl, f32 speed);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(MapW49DCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void *entity_spawn_actor_spell(MapW49DCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern void map_lurker_action_watch(MapW49DCtrl *ctrl, MapW49DActor *actor);
extern void map_lurker_action_strafe(MapW49DCtrl *ctrl, MapW49DActor *actor);
extern void map_lurker_action_attack(MapW49DCtrl *ctrl, MapW49DActor *actor);
extern void map_lurker_action_step(MapW49DCtrl *ctrl, MapW49DActor *actor);

void map_w49_d_lurker_spit(MapW49DCtrl *ctrl, MapW49DActor *actor) {
    MapW49DModel *model;

    switch (ctrl->step_state) {
    case 0:
        entity_free_voice(ctrl, 1);
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        {
            f32 blend_speed = 0.15f;

            entity_w31_d_turn_toward_target(ctrl, 10.0f);
            entity_act_c_blend_or_play(ctrl, 0, 9, ctrl->step_timer, 0xF, blend_speed, 0);
            if (entity_act_c_blend_or_play(ctrl, 1, 9, ctrl->step_timer, 0xF, blend_speed, 0) != 0) {
                model = actor->model;
                if (model->bones[10].state_id >= 0xBU) {
                    entity_spawn_actor_spell(ctrl, 0x92, 1, model->bones[13].mat[3], actor->rot);
                    ctrl->step_timer = 0;
                    ctrl->step_state += 1;
                }
            }
        }
        break;
    case 2:
        if (entity_act_c_is_anim_finished(actor, 1, 9) != 0) {
            entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, map_lurker_action_strafe, map_lurker_action_watch, map_lurker_action_watch, map_lurker_action_step);
        }
        break;
    }
}
