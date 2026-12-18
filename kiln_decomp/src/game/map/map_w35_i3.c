/* Map zone C guardian beam attack helper (0x001516E8 - 0x001517FC). */
#include "common.h"
#include "map/map_w35_i.h"

extern void entity_calc_pitch_yaw_angles(f32 *out_angles, f32 *from_pos, f32 *to_pos);
extern s32 entity_play_actor_anim(MapW35IActor *actor, s32 channel, s32 anim_id, s32 loop);
extern void *entity_spawn_actor_spell(MapW35ICtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);

void map_w35_i_fire_beam(MapW35ICtrl *ctrl, s32 anim_id, u16 effect_id, s32 attack_idx) {
    f32 angles[4];
    f32 aim_pos[4];
    f32 *target_pos;
    MapW35IActor *actor;
    f32 wrapped_yaw;

    actor = ctrl->actor;
    entity_play_actor_anim(actor, 0, anim_id, 0);
    target_pos = ctrl->target_pos;
    aim_pos[0] = target_pos[0];
    aim_pos[1] = target_pos[1] + 50.0f;
    aim_pos[2] = target_pos[2];
    aim_pos[3] = 0.0f;
    entity_calc_pitch_yaw_angles(angles, actor->model->bones[19].mat[3], aim_pos);
    if (effect_id == 0x97) {
        angles[1] = actor->rot[1];
    } else {
        wrapped_yaw = angles[1] + TWO_PI;
        angles[1] = wrapped_yaw - (f32)(s32)(wrapped_yaw / TWO_PI) * TWO_PI - PI;
    }
    entity_spawn_actor_spell(ctrl, effect_id, attack_idx, actor->model->bones[19].mat[3], angles);
    map_w35_i_set_eye_visible(ctrl, 0);
}
