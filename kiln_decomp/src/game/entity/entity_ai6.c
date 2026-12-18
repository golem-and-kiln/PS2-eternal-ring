/* Entity caster summon helper and sub-timer reset. */
#include "common.h"
#include "entity/entity_ai.h"

extern EntityAiSummon *entity_spawn_actor_spell(EntityAiCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern s32 entity_caster_is_summon_active(EntityAiCtrl *ctrl, EntityAiSummon *summon);

void entity_caster_ensure_summon(EntityAiCtrl *ctrl) {
    EntityAiActor *actor;

    if (entity_caster_is_summon_active(ctrl, ctrl->linked_entity) == 0) {
        actor = ctrl->actor;
        ctrl->linked_entity = entity_spawn_actor_spell(ctrl, 0xAE, 2, actor->model->bones[11].mat[3], actor->rot);
    }
}

void entity_ai_reset_sub_timers(EntityAiCtrl *ctrl) {
    ctrl->action_timer = 0;
    ctrl->phase_timer = 0;
}
