/* Stalker spit attack state (0x00142058). */
#include "common.h"
#include "map/map_w48_b.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern void *entity_w44_e_spawn_aimed_bone_spell(void *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx);
extern void player_stalker_orbit_chase(void *ctrl, void *target);

void map_w48_b_stalker_spit_attack(MapW48BStalkerCtrl *ctrl, MapW48BActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_motion_op_b890(ctrl, 0xB, ctrl->step_timer, 0x32, 0, 0.08f) != 0) {
            entity_w44_e_spawn_aimed_bone_spell(ctrl, 0x89, 1, 9);
            ctrl->step_state += 1;
        }
        break;
    case 1:
        if (entity_motion_op_ba30(actor, 0xB) != 0) {
            entity_w31_d_queue_step_handler(ctrl, player_stalker_orbit_chase);
        }
        break;
    }
}
