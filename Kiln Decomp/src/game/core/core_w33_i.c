/* Bone and spell collision queries against player and actor bounds (0x00120C78 - 0x00120D9F). */
#include "common.h"
#include "core/core_w33_i.h"

void core_w33_i_noop(void) {
}

s32 core_w33_i_check_bone_player_hit(s32 actor, s32 bone_id, s32 mode, f32 radius, f32 height) {
    f32 bone_pos[4];
    f32 target_pos[4];

    target_pos[0] = game_camera.pos[0];
    target_pos[1] = player_eye_height_offset[0];
    target_pos[2] = game_camera.pos[2];
    CORE_W33_I_COLLISION->hit = 0;
    gfx_find_nth_bone_marker_pos(actor, bone_id, bone_pos, mode);
    core_w45_d_point_cylinder(bone_pos, target_pos, radius * radius, height);
    return CORE_W33_I_COLLISION->hit;
}

s32 core_w33_i_check_spell_actor_hit(CoreW33IActorSlot *slot, CoreW33ISpell *spell, s32 mode) {
    CoreW33IActor *actor;
    CoreW33ISpellMeta *meta;
    f32 reach;

    actor = slot->actor;
    meta = spell->meta;
    if (mode == 0) {
        reach = meta->radius_a;
        if (meta->shape_a != 0) {
            core_w45_d_cylinder_cylinder(actor->pos, spell->pos, actor->radius, actor->height, reach, meta->height_a);
        } else {
            goto sphere_check;
        }
    } else {
        reach = meta->radius_b;
        if (meta->shape_b == 0) {
        sphere_check:
            game_loop_b_sphere_cylinder(actor->pos, spell->pos, actor->radius, actor->height, reach);
        } else {
            core_w45_d_cylinder_cylinder(actor->pos, spell->pos, actor->radius, actor->height, reach, meta->height_b);
        }
    }
    return CORE_W33_I_COLLISION->hit;
}
