/* Entity controller array initialization, hierarchy linking, and initial step dispatch (0x001316A8 - 0x001318A0). */
#include "common.h"
#include "entity/entity_w49_c.h"

void entity_w49_c_init_controllers(s32 count, EntityW49CCtrl *ctrls, EntityW49CActor *actors) {
    s32 i;
    EntityW49CCtrl *ctrl;
    EntityW49CActor *actor;
    EntityW49CActorParams *params;

    entity_init_reset_flag = 0;
    ctrl = ctrls;
    actor = actors;
    for (i = 0; i < count; i++, ctrl++, actor++) {
        params = actor->params;
        if (actor->data->entity_id >= 0x41) {
            actor->data->entity_id = 0;
        }
        ctrl->index = i;
        entity_init_controller(ctrl, actor, actor->data->entity_id);
        ctrl->init_param = params->init_param;
        if (params->spawn_mode == 2) {
            if ((stage_entity_spawn_flags[current_stage_id][i / 8] >> (i % 8)) & 1) {
                ctrl->init_param = 0;
                ctrl->health = 0;
                ctrl->flags |= 0x80;
                actor->flags |= 4;
                ctrl->sub_index = 0;
            }
        }
        if (params->parent_index != 0 && params->parent_index < count) {
            ctrl->parent = &ctrls[params->parent_index];
        } else {
            ctrl->parent = NULL;
        }
        ctrl->child = NULL;
        ctrl->sibling = NULL;
    }
    ctrl = ctrls;
    for (i = 0; i < count; i++, ctrl++) {
        ctrl->child = entity_act_d_find_first_child(ctrl, ctrls, count);
        if (ctrl->parent != NULL) {
            entity_attach_child(ctrl->parent, ctrl);
        }
    }
    ctrl = ctrls;
    for (i = 0; i < count; i++, ctrl++) {
        if (!(ctrl->flags & 0x80)) {
            entity_w31_d_call_step_handler(ctrl, entity_init_step_table[ctrl->entity_id]);
        }
    }
}
