/* Map object creature AI initialization and special attack callback (0x0014BF40 - 0x0014C10C). */
#include "common.h"
#include "map/map_w30_b.h"

extern s32 entity_act_c_blend_or_play(MapW30BCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(MapW30BActor *actor, s32 channel, s32 anim_id);
extern void entity_act_c_set_bone_channel_mask_range(MapW30BActor *actor, s32 start_bone, s32 end_bone, s32 mask);
extern void entity_set_part_flag(MapW30BActor *actor, s32 index, s8 flag);
extern s32 entity_play_actor_anim(MapW30BActor *actor, s32 channel, s32 anim_id, s32 loop);
extern void entity_w31_a_world_to_bone_local(f32 *out_pos, MapW30BActor *actor, s32 bone_idx, f32 *target_pos);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 mapobj_register_callbacks(MapW30BCtrl *ctrl);
extern void mapobj_set_action(MapW30BCtrl *ctrl, MapW30BActionFn action_fn);
extern void mapobj_step_chase_motion(MapW30BCtrl *ctrl, MapW30BActor *actor);
extern void mapobj_trigger_death_fx(MapW30BCtrl *ctrl);
extern void mapobj_update_primary(MapW30BCtrl *ctrl, MapW30BActor *actor);

void map_w30_b_nop(void) {
}

void map_w30_b_init(MapW30BCtrl *ctrl) {
    ctrl->track_target = 0;
    ctrl->action_timer = 0;
    ctrl->action_fn = NULL;
    ctrl->aim_yaw = 0;
    ctrl->aim_enabled = 1;
    entity_set_part_flag(ctrl->actor, 2, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x1B, 0x24, 2);
    ctrl->on_update = mapobj_update_primary;
    ctrl->on_hit_a = map_w30_b_on_hit;
    ctrl->on_hit_b = map_w30_b_on_hit;
    ctrl->on_die = map_w30_b_on_die;
    mapobj_register_callbacks(ctrl);
    mapobj_set_action(ctrl, mapobj_step_chase_motion);
}

void map_w30_b_special_action(MapW30BCtrl *ctrl, MapW30BActor *actor) {
    f32 bone_pos[4];

    switch (ctrl->step_state) {
    case 0:
        ctrl->action_param = 0;
        ctrl->sub_counter = 0;
        ctrl->step_state += 1;
        entity_play_sfx_channel_default(ctrl, 4);
        /* fallthrough */
    case 1:
        entity_w31_a_world_to_bone_local(bone_pos, actor, 5, ctrl->target_pos);
        if ((entity_act_c_blend_or_play(ctrl, 0, 0xB, ctrl->step_timer, 0x14, 0.2f, 0) != 0) &&
            (entity_act_c_is_anim_finished(actor, 0, 0xB) != 0)) {
            entity_play_actor_anim(actor, 0, 0x11, 1);
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        if ((ctrl->step_timer & 0xF) == 0) {
            mapobj_trigger_death_fx(ctrl);
            ctrl->action_param += 1;
            if (ctrl->action_param >= 5) {
                mapobj_register_callbacks(ctrl);
            }
        }
        break;
    }
}
