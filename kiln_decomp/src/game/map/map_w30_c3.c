/* Map object flyer idle animation setup (0x0014E3E8 - 0x0014E450). */
#include "common.h"
#include "map/map_w30_c.h"

extern s32 entity_play_actor_anim(MapW30CActor *actor, s32 channel, s32 anim_id, s32 loop);

void map_w30_c_flyer_idle_setup(MapW30CCtrl *ctrl, MapW30CActor *actor) {
    if (ctrl->step_state == 0) {
        entity_play_actor_anim(actor, 0, 0, 1);
        entity_play_actor_anim(actor, 1, 0, 1);
        ctrl->step_state++;
    }
}
