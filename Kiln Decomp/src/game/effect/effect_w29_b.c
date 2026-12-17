/* Spell target tracking, damage-target setup, and ballistic pitch helpers. */
#include "common.h"
#include "effect/effect_w29_b.h"
#include <string.h>

s32 effect_w29_b_copy_target_pos(EffectW29BSpell *spell) {
    EffectW29BActorSlot *target = spell->target;

    if (target == NULL) {
        return -1;
    }
    Vector_Copy(spell->pos, target->actor->pos);
    return 0;
}

s32 effect_w29_b_copy_target_xz(EffectW29BSpell *spell) {
    EffectW29BActorSlot *target = spell->target;

    if (target == NULL) {
        return -1;
    }
    spell->pos[0] = target->actor->pos[0];
    spell->pos[2] = target->actor->pos[2];
    return 0;
}

s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y) {
    f32 floor_y;
    s32 hit;

    hit = core_find_stage_floor_y(pos, &floor_y);
    *out_y = floor_y;
    if (hit == 0 || hit == 2) {
        return 1;
    }
    return 0;
}

void effect_w29_b_init_actor_target(f32 *pos, EffectW29BDamageTarget *target, EffectW29BActorSlot *actor_slot) {
    if (actor_slot != NULL) {
        EffectW29BActorMeta *meta = actor_slot->actor->meta;

        target->pos = pos;
        target->resist_table = meta->resist_table;
        target->guard_rate = meta->guard_rate;
        target->extra_data = actor_slot->extra_data;
    }
}

void effect_w29_b_init_player_target(f32 *pos, EffectW29BDamageTarget *target) {
    target->pos = pos;
    target->resist_table = sound_player_base_stats.resist_table;
    target->guard_rate = 0;
    target->extra_data = sound_player_base_stats.equip_data;
}

void effect_w29_b_max_actor_mark(EffectW29BActorSlot *actor_slot, s32 value) {
    if (actor_slot != NULL && actor_slot->spell_mark <= value) {
        actor_slot->spell_mark = value;
    }
}

void effect_w29_b_set_active_actor_marks(s32 value) {
    s32 count = effect_targetable_actor_count;

    if (count > 0) {
        EffectW29BActorSlot **slot = effect_targetable_actor_slots;

        do {
            count--;
            (*slot)->spell_mark = value;
            slot++;
        } while (count != 0);
    }
}

void effect_w29_b_max_actor_rank(EffectW29BActorSlot *actor_slot, s32 value) {
    if (actor_slot != NULL && actor_slot->spell_rank <= value) {
        actor_slot->spell_rank = value;
    }
}

f32 effect_w29_b_get_actor_resist(EffectW29BActorSlot *actor_slot, s32 index) {
    return actor_slot->actor->meta->resist_table[index];
}

s32 effect_w29_b_get_target_bounds(EffectW29BSpell *spell, f32 *out_radius, f32 *out_half_height, f32 scale) {
    EffectW29BActorSlot *target = spell->target;
    EffectW29BActorData *actor;
    f32 half_height;
    f32 radius;

    if (target == NULL) {
        return 1;
    }
    actor = target->actor;
    half_height = actor->height * 0.5f;
    radius = actor->radius;
    if (out_half_height != NULL) {
        *out_half_height = half_height * scale;
        *out_radius = radius * scale;
    }
    return 0;
}

f32 effect_w29_b_calc_launch_pitch(EffectW29BSpell *spell) {
    f32 target_pos[4];
    f32 dist_xz;
    f32 delta_y;
    f32 ratio;
    f32 arc_angle;

    memset(target_pos, 0, sizeof(target_pos));
    target_pos[3] = 1.0f;
    Vector_Copy(target_pos, effect_camera_spawn_pos);
    target_pos[1] -= player_render_height[0] * 0.5f;
    dist_xz = Vec_DistanceXZ(target_pos, spell->pos);
    delta_y = target_pos[1] - spell->pos[1];
    if (spell->move_speed == 0.0f) {
        arc_angle = PI * 0.25f;
    } else {
        ratio = (dist_xz * 0.294f) / (spell->meta->speed * spell->meta->speed);
        if (1.0f < ratio) {
            arc_angle = PI * 0.25f;
        } else {
            arc_angle = asinf(ratio) * 0.5f;
        }
    }
    return arc_angle + atan2f(-delta_y, dist_xz);
}

void effect_w29_b_set_spell_faction(EffectW29BSpell *spell, s32 faction) {
    if (spell != NULL) {
        spell->flags.raw = (spell->flags.raw & ~0x300) | ((faction & 0xFF) << 8);
    }
}
