/* Map zone B jump effect spawner A (0x001462D8 - 0x0014634F). */
#include "common.h"
#include "map/map_zone_b.h"

extern void *entity_ctrl_spawn_local_effect(MapZoneBCtrl *ctrl, u16 effect_id, s32 flag, f32 *local_pos, f32 *rot);

extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);

void map_zone_b_spawn_jump_fx_a(MapZoneBCtrl *ctrl, MapZoneBActor *actor, s32 bone_state) {
    if (bone_state == 1) {
        entity_play_sfx_channel_default(ctrl, 5);
    }
    if (bone_state == 8) {
        entity_ctrl_spawn_local_effect(ctrl, 0x8F, 2, (f32 *)0x17, actor->rot);
    }
}
