/* Inventory/magic grants, consumable item effects, skeletal animation blending, and spell helpers. */
#include "common.h"
#include "entity/entity_item_anim_spell.h"
#include <stdlib.h>

static void copy_anim_vec4(f32 *dst, const f32 *src) {
    s32 i;

    for (i = 0; i < 4; i++) {
        dst[i] = src[i];
    }
}

void entity_add_inventory_count(s32 entry_id, s32 delta) {
    if (entry_id < 0xC8) {
        item_icon_flags[entry_id] += (s8)delta;
        if (item_icon_flags[entry_id] <= 0) {
            if (game_work_state.equipped_item_id == entry_id) {
                game_work_state.equipped_item_id = 0;
            }
        }
        if (item_icon_flags[entry_id] >= 0x63) {
            item_icon_flags[entry_id] = 0x63;
        }
    } else if (entry_id < 0x12C) {
        s32 ring_icon_idx = entry_id - 0xC8;

        ring_icon_flags[ring_icon_idx] += (s8)delta;
        if (ring_icon_flags[ring_icon_idx] <= 0) {
            if (player_render_work.equipped_ring_id == ring_icon_idx) {
                player_render_work.equipped_ring_id = 0;
            }
        }
        if (ring_icon_flags[ring_icon_idx] >= 0x63) {
            ring_icon_flags[ring_icon_idx] = 0x63;
        }
    } else if (entry_id < 0x1F4) {
        s32 ring_idx = entry_id - 0x12C;

        game_work_state.ring_owned_flags[ring_idx >> 5] |= 1U << (ring_idx & 0x1F);
        ring_owned_counts[ring_idx] += (s8)delta;
        if (ring_owned_counts[ring_idx] <= 0) {
            ring_owned_counts[ring_idx] = 0;
        }
        if (ring_owned_counts[ring_idx] >= 0x63) {
            ring_owned_counts[ring_idx] = 0x63;
        }
    } else {
        s32 magic_idx = entry_id - 0x1F4;

        magic_level_table[magic_idx] += (s8)delta;
        if (magic_level_table[magic_idx] <= 0) {
            magic_level_table[magic_idx] = 0;
        }
        if (magic_level_table[magic_idx] >= 0x63) {
            magic_level_table[magic_idx] = 0x63;
        }
    }
}

void entity_use_consumable_item(s32 item_id) {
    EntityItemRecord *item_entry;
    EntityItemTargetSlot *target_slot;
    s32 elem_idx;

    if (player_render_work.overlay_timer != 0) {
        return;
    }

    item_entry = (EntityItemRecord *)(item_info_table + (item_id << 7));
    Memory_CopyWords(&entity_active_item_record, item_entry, 0x20);

    if (item_entry->consume_mode == 0) {
        item_icon_flags[item_id] -= 1;
        if (item_icon_flags[item_id] <= 0) {
            item_icon_flags[item_id] = 0;
            if (item_id == game_work_state.equipped_item_id) {
                game_work_state.equipped_item_id = 0;
            }
        }
    } else if (item_entry->consume_mode != 1) {
        if ((rand() % 256) < item_entry->consume_chance) {
            item_icon_flags[item_id] -= 1;
            if (item_icon_flags[item_id] <= 0) {
                item_icon_flags[item_id] = 0;
            }
        }
    }

    target_slot = player_render_work.item_target;
    if (target_slot != NULL) {
        u16 script_id = target_slot->meta->item_script_id;

        if (script_id != 0) {
            libdev_spawn_script_vm(script_id, (s32)(s64)target_slot);
        } else {
            libdev_spawn_script_vm(0x7FFE, (s32)(s64)target_slot);
        }
    } else {
        libdev_spawn_script_vm(0x7FFE, 0);
    }

    if (player_render_work.overlay_timer != 0) {
        return;
    }

    switch (item_entry->effect_type) {
    case 0x33:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x204, 0x40007F);
        entity_w41_c_add_hp(item_entry->param_a);
        break;
    case 0x34:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x204, 0x3E007F);
        entity_w41_c_add_hp(item_entry->param_a);
        break;
    case 0x35:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x204, 0x3C007F);
        entity_w41_c_add_hp(item_entry->param_a);
        break;
    case 0x36:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x204, 0x4A007F);
        entity_w41_c_add_mp(item_entry->param_a);
        break;
    case 0x37:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x204, 0x48007F);
        entity_w41_c_add_mp(item_entry->param_a);
        break;
    case 0x38:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x204, 0x46007F);
        entity_w41_c_add_mp(item_entry->param_a);
        break;
    case 0x39:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x214, 0x40007F);
        entity_w41_c_add_hp(item_entry->param_a);
        entity_w41_c_add_mp(item_entry->param_b);
        break;
    case 0x3A:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x214, 0x3C007F);
        game_work_state.cur_hp = game_work_state.max_hp;
        game_work_state.cur_mp = game_work_state.max_mp;
        break;
    case 0x3B:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x214, 0x3E007F);
        player_status_timer_c[0] = 0;
        break;
    case 0x3C:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x214, 0x3E007F);
        player_status_timer_d[0] = 0;
        break;
    case 0x3D:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x214, 0x3E007F);
        player_status_timer_a[0] = 0;
        break;
    case 0x3E:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x214, 0x3E007F);
        player_status_timer_b[0] = 0;
        break;
    case 0x3F:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x214, 0x32007F);
        player_render_work.overlay_duration = (u16)item_entry->param_a;
        break;
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x214, 0x38007F);
        entity_w41_c_add_element_exp(item_entry->effect_type - 0x40, item_entry->param_a);
        break;
    case 0x46:
        player_render_work.overlay_timer = 0x2A;
        sound_ops_a_play_se_simple(0x214, 0x38007F);
        for (elem_idx = 0; elem_idx < 7; elem_idx++) {
            entity_w41_c_add_element_exp(elem_idx, item_entry->param_a);
        }
        break;
    default:
        break;
    }
}

void entity_init_actor_anim_pose(EntityAnimActor *actor) {
    EntityAnimBone *bone = actor->bones;
    EntityAnimBoneTrack *base_tracks = actor->anim_bank->tracks[0];
    s32 bone_idx;
    s32 channel_idx;

    for (bone_idx = 0; bone_idx < (s32)actor->bone_count; bone_idx++, bone++) {
        EntityAnimKeyframe *initial_kf = base_tracks[bone_idx].keyframes;

        bone->skip_anim = 0;
        bone->anim_id = 0;
        bone->channel_mask = 1;
        bone->frame_timer = 0;
        bone->keyframe_idx = 0;
        copy_anim_vec4(bone->pos, initial_kf->pos);
        copy_anim_vec4(bone->rot, initial_kf->rot);
        copy_anim_vec4(bone->scale, initial_kf->scale);
    }

    for (channel_idx = 0; channel_idx < 8; channel_idx++) {
        actor->channel_anims[channel_idx] = 0xFF;
    }
    actor->loop_mask = 1;
    actor->active_mask = 1;
}

void entity_step_actor_anim(EntityAnimActor *actor, s32 channel_mask, s32 step_delta, f32 blend_alpha) {
    EntityAnimBank *anim_bank = actor->anim_bank;
    EntityAnimBone *bone = actor->bones;
    s32 bone_idx;

    for (bone_idx = 0; bone_idx < (s32)actor->bone_count; bone_idx++, bone++) {
        u8 anim_id;
        EntityAnimBoneTrack *track;
        EntityAnimClip *clip;
        EntityAnimKeyframe *keyframes;
        EntityAnimKeyframe *curr_kf;
        EntityAnimKeyframe *next_kf;
        f32 target_rot[4];
        f32 target_pos[4];
        f32 blend_t;
        s32 kf_idx;
        s32 last_kf_idx;
        u16 next_frame;

        if (bone->skip_anim != 0 || (bone->channel_mask & channel_mask) == 0) {
            continue;
        }

        anim_id = bone->anim_id;
        track = &anim_bank->tracks[anim_id][bone_idx];
        clip = anim_bank->clips[anim_id];
        keyframes = track->keyframes;
        if (keyframes == NULL || track->keyframe_count == 0) {
            continue;
        }

        kf_idx = bone->keyframe_idx;
        if (bone->frame_timer < keyframes[kf_idx].frame_time) {
            kf_idx = 0;
        }
        curr_kf = &keyframes[kf_idx];
        last_kf_idx = (s32)track->keyframe_count - 1;
        while (kf_idx < last_kf_idx && bone->frame_timer >= curr_kf[1].frame_time) {
            kf_idx++;
            curr_kf++;
        }
        bone->keyframe_idx = kf_idx;

        if (kf_idx + 1 < (s32)track->keyframe_count) {
            blend_t = (f32)(bone->frame_timer - curr_kf->frame_time) / (f32)curr_kf->duration;
            next_kf = curr_kf + 1;
        } else {
            blend_t = 1.0f;
            next_kf = curr_kf;
        }

        tex_ops_a_hermite_blend(target_rot, curr_kf->rot, next_kf->rot, curr_kf->rot_out_tan, next_kf->rot_in_tan, blend_t);
        tex_ops_a_hermite_blend(target_pos, curr_kf->pos, next_kf->pos, curr_kf->pos_out_tan, next_kf->pos_in_tan, blend_t);

        bone->rot[0] += (target_rot[0] - bone->rot[0]) * blend_alpha;
        bone->rot[1] += (target_rot[1] - bone->rot[1]) * blend_alpha;
        bone->rot[2] += (target_rot[2] - bone->rot[2]) * blend_alpha;
        bone->pos[0] += (target_pos[0] - bone->pos[0]) * blend_alpha;
        bone->pos[1] += (target_pos[1] - bone->pos[1]) * blend_alpha;
        bone->pos[2] += (target_pos[2] - bone->pos[2]) * blend_alpha;

        next_frame = (u16)(bone->frame_timer + step_delta);
        bone->frame_timer = next_frame;
        if ((u32)next_frame > clip->duration) {
            if (actor->loop_mask & channel_mask) {
                bone->frame_timer = (u16)((u32)next_frame % clip->duration);
                bone->keyframe_idx = 0;
            } else {
                bone->frame_timer = (u16)clip->duration;
            }
        }
    }
}

s32 entity_play_actor_anim(EntityAnimActor *actor, s32 channel, s32 anim_id, s32 loop) {
    s32 channel_bit;
    s32 bone_idx;
    EntityAnimBone *bone;

    if (anim_id < 0 || anim_id >= (s32)actor->anim_bank->clip_count) {
        return 0;
    }

    channel_bit = (s16)(1 << channel);
    if (loop != 0) {
        actor->loop_mask |= channel_bit;
    } else {
        actor->loop_mask &= ~channel_bit;
    }
    actor->active_mask |= channel_bit;
    actor->channel_anims[channel] = (u8)anim_id;

    bone = actor->bones;
    for (bone_idx = 0; bone_idx < (s32)actor->bone_count; bone_idx++, bone++) {
        if (bone->skip_anim == 0 && (bone->channel_mask & channel_bit) != 0) {
            bone->keyframe_idx = 0;
            bone->anim_id = (u8)anim_id;
            bone->frame_timer = 0;
        }
    }
    return 1;
}

s16 entity_apply_actor_spell_damage(EntitySpellCasterCtrl *ctrl, s32 attack_idx) {
    EntitySpellCasterData *caster_data = ctrl->actor->data;

    spell_damage_attacker_buf.power_data = &caster_data->attacks[attack_idx];
    spell_damage_attacker_buf.resist_table = caster_data->resist_table;
    spell_damage_attacker_buf.status_timers = ctrl->status_timers;

    spell_damage_defender_buf.power_data = &player_spell_power_buf;
    spell_damage_defender_buf.resist_table = game_work_state.total_elem_levels;
    spell_damage_defender_buf.status_immunity_mask = 0;
    spell_damage_defender_buf.status_timers = player_status_timer_a;
    spell_damage_defender_buf.mode_flag = 0x10;

    libdev_calc_player_spell_damage();

    game_work_state.hit_damage_accum += craft_preview_result.damage;
    if (craft_preview_result.damage != 0) {
        sound_ops_a_play_se_simple(ctrl->actor->data->attacks[attack_idx].sfx_id, 0x7F);
    }
    return craft_preview_result.damage;
}

EntitySpawnedSpell *entity_spawn_actor_spell(EntitySpellCasterCtrl *ctrl, s32 spell_id, s32 attack_idx, f32 *pos, f32 *rot) {
    EntitySpellDef *spell_def;
    EntitySpellAttackSpec *attack_spec;
    EntitySpawnedSpell *spawned;

    if (ctrl->status_timers[2] != 0) {
        return NULL;
    }

    entity_spell_spawn_flags = (entity_spell_spawn_flags & ~0xFFU) | (u32)ctrl->team_id;
    spell_def = (EntitySpellDef *)(spell_def_table + ((spell_id & 0xFFFF) << 6));
    attack_spec = &ctrl->actor->data->attacks[attack_idx];
    spawned = effect_w29_b_spawn_spell(spell_def->effect_id, pos, rot, (s32)(s64)attack_spec, entity_spell_spawn_flags);
    if (spawned != NULL) {
        spawned->spell_def = spell_def;
    }
    return spawned;
}

void entity_world_to_actor_local_neg_xz(f32 *out_local, EntityAnimActor *actor, f32 *world_pos) {
    sceVu0FMATRIX inv_mat;
    f32 delta[4];
    f32 neg_delta[4];

    Vector_Subtract(delta, world_pos, actor->pos);
    neg_delta[0] = -delta[0];
    neg_delta[1] = delta[1];
    neg_delta[2] = -delta[2];
    neg_delta[3] = 0.0f;
    entity_w31_a_build_actor_view_matrix(actor);
    entity_act_h_transpose_matrix(inv_mat, actor->world_mat);
    Vector_ApplyMatrix(out_local, inv_mat, neg_delta);
}
