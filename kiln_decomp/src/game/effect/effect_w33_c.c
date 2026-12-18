/* Effect camera flash and spell target search helpers (0x0017D108 - 0x0017D327). */
#include "common.h"
#include "effect/effect_w33_c.h"
#include <string.h>

void effect_w33_c_spawn_camera_flash(f32 *color, f32 alpha) {
    f32 pos[4];
    EffectW33CVec4 scale;
    s32 pitch_idx;
    s32 yaw_idx;
    f32 horiz;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    scale = effect_camera_flash_scale_vec4;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_params.life = 1;
    pitch_idx = (s32)((game_camera.rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((game_camera.rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    horiz = sin_cos_table[pitch_idx + 0x400] * 16.0f;
    pos[0] = game_camera.pos[0] - horiz * sin_cos_table[yaw_idx];
    pos[1] = game_camera.pos[1] - sin_cos_table[pitch_idx] * 16.0f;
    pos[2] = game_camera.pos[2] - horiz * sin_cos_table[yaw_idx + 0x400];
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    color[3] = alpha * 255.0f;
    effect_spawn_particle(0x6A, 0xA, pos, game_camera.rot, scale.vec, color);
}

void effect_w33_c_copy_camera_ground_pos(void) {
    Vector_Copy(effect_camera_spawn_pos, game_camera.pos);
    effect_camera_spawn_pos[1] = player_eye_height_offset[0];
}

void effect_w33_c_find_spell_target(EffectW33CSpell *spell) {
    EffectW33CActorSlot *target;
    f32 hit_pos[4];

    if (((spell->flags & 0x300) >> 8) == 1) {
        target = math_find_nearest_actor(spell->pos, hit_pos, spell->meta->range);
        if (target == NULL) {
            spell->target = NULL;
        } else {
            spell->target = target;
        }
    }
}
