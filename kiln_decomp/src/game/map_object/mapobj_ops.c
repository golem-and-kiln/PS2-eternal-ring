/* Primary map object AI and animation state helpers (0x0014C4D8 - 0x0014C630). */
#include "common.h"
#include "map_object/mapobj_ops.h"
#include "entity/entity_ctrl.h"

extern void entity_act_c_step_ctrl_masked(MapObjCtrl *ctrl, s32 slot_mask);
extern s32 entity_act_c_blend_or_play(MapObjCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
// match: caller passes s32 args and ignores return value to match original codegen
extern void entity_w30_e_spawn_aimed_spell_at_offset(MapObjCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 offset_y, f32 offset_xz);
extern void entity_actor_move_forward(MapObjActor *actor, f32 speed);
extern f32 entity_w31_d_turn_toward_target(MapObjCtrl *ctrl, f32 speed);
// match: caller uses s32/void* without module-private entity_w41_b_change_band_step_handler typedef
extern s32 entity_w41_b_change_band_step_handler(MapObjCtrl *ctrl, void *fn_a, void *fn_b, void *fn_c, void *fn_d, void *fn_e);
// match: callback signature in mapobj_ops.c
extern void map_w30_b_special_action(void);
extern void mapobj_ranged_attack_action(void *ctrl, void *actor);
// match: callback signature in mapobj_ops.c
extern void map_w30_b_attack_action(void);

void mapobj_step_idle_motion(MapObjCtrl *ctrl) {
    entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->action_timer, 0x14, 0.2f, 1);
}

void mapobj_nop_action(void) {
}

void mapobj_step_chase_motion(MapObjCtrl *ctrl, MapObjActor *actor) {
    entity_w31_d_turn_toward_target(ctrl, mapobj_chase_turn_rate);
    entity_actor_move_forward(actor, mapobj_chase_move_speed);
    entity_act_c_blend_or_play(ctrl, 1, 1, ctrl->action_timer, 0x14, 0.2f, 1);
}

void mapobj_update_primary(MapObjCtrl *ctrl, MapObjActor *actor) {
    ctrl->action_timer += 1;
    ctrl->action_fn(ctrl, actor);
    entity_act_c_step_ctrl_masked(ctrl, 2);
    if (ctrl->aim_enabled != 0) {
        MapObjModel *model;

        mapobj_aim_upper_bones(ctrl, actor);
        model = actor->model;
        model->bones[5].visible = 1;
        model->bones[3].visible = 1;
    } else {
        MapObjModel *model = actor->model;

        model->bones[5].visible = 0;
        model->bones[3].visible = 0;
    }
    entity_act_c_step_ctrl_masked(ctrl, 1);
}

s32 mapobj_register_callbacks(MapObjCtrl *ctrl) {
    return entity_w41_b_change_band_step_handler(ctrl, map_w30_b_special_action, map_w30_b_special_action, mapobj_ranged_attack_action, map_w30_b_attack_action, map_w30_b_attack_action);
}

void mapobj_trigger_death_fx(MapObjCtrl *ctrl) {
    entity_ctrl_spawn_bone_back_fx((EntityCtrl *)ctrl, 0xA6, 2, 5);
}

void mapobj_spawn_bone17_fx(MapObjCtrl *ctrl) {
    entity_w30_e_spawn_aimed_spell_at_offset(ctrl, 0xA5, 1, ctrl->actor->model->bones[17].mat[3], 0.0f, 10.0f);
}
