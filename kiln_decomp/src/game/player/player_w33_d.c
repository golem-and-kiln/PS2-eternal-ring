/* Player spell floor snap and camera distance attenuation helpers (part 1: 0x001A06E0 - 0x001A095F). */
#include "common.h"
#include "player/player_w33_d.h"
#include <string.h>

void player_w33_d_emit_ring_burst(f32 *pos) {
    f32 work_vec[4];
    PlayerW33DVec4 scale;
    PlayerW33DVec4 color;

    memset(work_vec, 0, sizeof(work_vec));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x28;
    effect_particle_extra.param_00 = 5.0f;
    effect_particle_params.fade = 0xF;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 7.5f;
    work_vec[3] = 1.0f;
    effect_particle_extra.param_08 = 0.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    scale.vec[1] = 0.0f;
    scale.vec[2] = 2.0f;
    scale.vec[0] = 2.0f;
    effect_spawn_particle(0x7F, 0xB, pos, work_vec, scale.vec, color.vec);
}

void player_w33_d_noop(void) {
}

s32 player_w33_d_snap_target_to_floor(PlayerW33DSpell *spell) {
    PlayerW33DTarget *target;
    f32 *spell_pos;

    target = spell->target;
    if (target == NULL) {
        return -1;
    }
    spell_pos = spell->pos;
    Vector_Copy(spell_pos, target->actor->pos);
    return (player_w33_d_snap_pos_to_floor(spell_pos) == 0) ? 0 : -1;
}

s32 player_w33_d_snap_pos_to_floor(f32 *pos) {
    f32 probe_pos[4];
    f32 floor_y;

    memset(probe_pos, 0, sizeof(probe_pos));
    probe_pos[3] = 1.0f;
    Vector_Copy(probe_pos, pos);
    probe_pos[1] -= 50.0f;
    if (effect_w29_b_check_floor(probe_pos, (s32 *)&floor_y) == 0) {
        pos[1] = floor_y - 2.0f;
        return 0;
    }
    return -1;
}

f32 player_w33_d_calc_cam_dist_atten(PlayerW33DSpell *spell, f32 max_dist) {
    f32 dist;
    f32 remaining;
    f32 clamped;

    dist = Vec_DistanceXZ(game_camera.pos, spell->pos);
    remaining = max_dist - dist;
    clamped = !(remaining < 0.0f) ? remaining : 0.0f;
    if (dist < max_dist * 0.5f) {
        return 1.0f;
    }
    return (clamped / max_dist) * 2.0f;
}
