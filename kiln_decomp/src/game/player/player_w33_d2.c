/* Player target HP ratio, aura emitter, scale, and center snap helpers (part 2: 0x001A0C08 - 0x001A0E63). */
#include "common.h"
#include "player/player_w33_d.h"
#include <string.h>

f32 player_w33_d_get_target_hp_ratio(PlayerW33DSpell *spell) {
    PlayerW33DTarget *target;
    s16 max_hp;

    target = spell->target;
    if (target == NULL) {
        return 0.0f;
    }
    max_hp = enemy_def_table[target->enemy_id].max_hp;
    if (max_hp <= 0) {
        return 0.0f;
    }
    return (f32)target->cur_hp / (f32)max_hp;
}

void player_w33_d_emit_target_aura(PlayerW33DSpell *spell, f32 scale_factor) {
    f32 work_pos[4];
    f32 work_rot[4];
    f32 scale[4];
    f32 color[4];
    f32 aura_scale;

    memset(work_pos, 0, sizeof(work_pos));
    work_pos[3] = 1.0f;
    memset(work_rot, 0, sizeof(work_rot));
    work_rot[3] = 1.0f;
    memset(scale, 0, sizeof(scale));
    scale[3] = 1.0f;
    memset(color, 0, sizeof(color));
    effect_particle_params.life = 1;
    color[3] = 128.0f;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    aura_scale = player_w33_d_get_target_scale(spell) * player_w33_d_get_target_hp_ratio(spell);
    scale[0] = scale[1] = scale[2] = aura_scale;
    menu_spell_get_palette_color(color, 3, 1.0f);
    Vector_Scale(color, color, scale_factor);
    effect_spawn_particle(0x59, 9, spell->pos, spell->vel, scale, color);
}

f32 player_w33_d_get_target_scale(PlayerW33DSpell *spell) {
    PlayerW33DTarget *target;
    PlayerW33DActor *actor;
    f32 radius;
    f32 half_height;

    target = spell->target;
    if (target == NULL) {
        return 1.0f;
    }
    actor = target->actor;
    radius = actor->scale_base;
    half_height = actor->scale_alt * 0.5f;
    radius = (radius < half_height) ? half_height : radius;
    return (radius / 6.25f) * 1.5f;
}

s32 player_w33_d_snap_to_target_center(PlayerW33DSpell *spell) {
    PlayerW33DTarget *target;

    target = spell->target;
    if (target == NULL) {
        return -1;
    }
    Vector_Copy(spell->pos, target->actor->pos);
    spell->pos[1] -= target->actor->scale_alt * 0.5f;
    return 0;
}
