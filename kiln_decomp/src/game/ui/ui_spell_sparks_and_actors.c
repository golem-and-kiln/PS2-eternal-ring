/* Spell color cycling, spark/burst particle emitters, and active actor slot / player HP update. */
#include "common.h"
#include "ui/ui_spell_sparks_and_actors.h"
#include <math.h>
#include <stdlib.h>

void ui_sample_cycle_color(UiSparkSpellEffect *spell, f32 *dst_color) {
    f32 first_color[4];
    f32 second_color[4];
    f32 blend;
    s32 palette_idx;

    blend = (f32)(spell->timer % 20U) / 20.0f;
    palette_idx = (s32)((spell->timer % 60U) / 20U);

    Vector_Copy(first_color, &ui_cycle_palette_table[palette_idx]);
    Vector_Scale(first_color, first_color, blend);
    Vector_Copy(second_color, &ui_cycle_palette_table[palette_idx + 1]);
    Vector_Scale(second_color, second_color, 1.0f - blend);
    Vector_Add(dst_color, first_color, second_color);
}

void ui_spawn_spell_spark_scatter(UiSparkSpellEffect *spell) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiSparkVec4 spawn_scale;
    UiSparkVec4 spawn_color;
    f32 radial_dist;
    s32 life;

    spawn_scale = wind_spell_unit_vec;
    spawn_color = wind_spell_gray_color;

    spawn_scale.vec[0] = 0.0f;
    spawn_scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 18.0f) + 8.0f;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_10 = 0.0f;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[1] = 144.0f;
    effect_particle_extra.color[2] = 96.0f;
    spawn_color.vec[0] = 96.0f;
    spawn_color.vec[1] = 108.0f;
    spawn_color.vec[2] = 32.0f;

    Vector_Copy(spawn_pos, spell->pos);
    spawn_vel[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
    spawn_vel[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
    radial_dist = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 96.0f) + 32.0f;
    spawn_scale.vec[2] = radial_dist;

    spawn_pos[0] -= (radial_dist * cosf(spawn_vel[0])) * sinf(spawn_vel[1]);
    spawn_pos[1] -= radial_dist * sinf(spawn_vel[0]);
    spawn_pos[2] -= (radial_dist * cosf(spawn_vel[0])) * cosf(spawn_vel[1]);

    life = (rand() % 5) + 0xF;
    effect_particle_params.life = life;
    effect_spawn_particle(1, 0x10, spawn_pos, spawn_vel, spawn_scale.vec, spawn_color.vec);
}

void ui_spawn_spell_palette_scatter(UiSparkSpellEffect *spell) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiSparkVec4 spawn_scale;
    UiSparkVec4 spawn_color;
    f32 radial_dist;
    s32 life;

    spawn_scale = wind_spell_unit_vec;
    spawn_color = wind_spell_gray_color;

    spawn_scale.vec[0] = 0.0f;
    spawn_scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 18.0f) + 8.0f;
    effect_particle_extra.param_10 = 0.0f;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;

    Vector_Copy(spawn_pos, spell->pos);
    spawn_vel[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
    spawn_vel[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
    radial_dist = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 96.0f) + 32.0f;
    spawn_scale.vec[2] = radial_dist;

    spawn_pos[0] -= (radial_dist * cosf(spawn_vel[0])) * sinf(spawn_vel[1]);
    spawn_pos[1] -= radial_dist * sinf(spawn_vel[0]);
    spawn_pos[2] -= (radial_dist * cosf(spawn_vel[0])) * cosf(spawn_vel[1]);

    life = (rand() % 5) + 0xF;
    effect_particle_params.life = life;
    menu_spell_get_palette_color(spawn_color.vec, 0xA, 1.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 0xA, 0.0f);
    effect_spawn_particle(1, 0x10, spawn_pos, spawn_vel, spawn_scale.vec, spawn_color.vec);
}

void ui_spawn_core_orb_sparks(UiSparkSpellEffect *spell) {
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiSparkVec4 spawn_scale;
    UiSparkVec4 spawn_color;
    UiSparkOrbNode *orb;

    orb = spell->orb;
    effect_particle_extra.param_00 = 0.0f;
    spawn_scale = wind_spell_unit_vec;
    spawn_color = wind_spell_white_color;

    effect_particle_params.life = 0x3C;
    effect_particle_params.fade = 0x14;
    effect_particle_params.ctrl = 0;
    effect_particle_params.param_08 = 0;
    effect_particle_params.param_10 = 0;
    effect_particle_extra.param_10 = 0.05f;
    effect_particle_extra.color[0] = 4.0f;
    effect_particle_extra.color[1] = 4.0f;
    effect_particle_extra.color[2] = 4.0f;

    spawn_vel[0] = effect_particle_extra.param_00;
    spawn_vel[1] = -1.5707963705062866f;
    spawn_vel[2] = effect_particle_extra.param_00;

    spawn_scale.vec[0] = 1.0f;
    spawn_scale.vec[1] = 1.0f;
    spawn_scale.vec[2] = 1.0f;

    spawn_color.vec[0] = 96.0f;
    spawn_color.vec[1] = 96.0f;
    spawn_color.vec[2] = 96.0f;

    effect_spawn_particle(0x21, 0x20, orb->pos, spawn_vel, spawn_scale.vec, spawn_color.vec);
}

void ui_spawn_ring_burst_sparks(UiSparkSpellEffect *spell) {
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiSparkVec4 spawn_scale;
    UiSparkVec4 spawn_color;

    spawn_scale = wind_spell_unit_vec;
    spawn_color = wind_spell_gray_color;

    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;

    menu_spell_get_palette_color(spawn_color.vec, 2, 0.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);

    Vector_Copy(spawn_vel, spell->rot);
    spawn_vel[0] += 1.5707963705062866f;
    spawn_vel[1] = 0.0f;
    spawn_scale.vec[0] = 0.0f;
    spawn_scale.vec[1] = 4.0f;
    effect_spawn_particle(0x17, 0x12, spell->pos, spawn_vel, spawn_scale.vec, spawn_color.vec);

    spawn_scale.vec[0] = 0.0f;
    spawn_scale.vec[1] = 2.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 2, 1.0f);
    effect_spawn_particle(0x3B, 0x12, spell->pos, spawn_vel, spawn_scale.vec, spawn_color.vec);
}

void ui_update_active_actor_slots_and_hp(void) {
    f32 cam_delta[4];
    f32 drop_pos[4];
    f32 drop_rot[4];
    UiActorLoopSlot *slot;
    UiActorLoopActor *actor;
    UiActorLoopConfig *config;
    f32 *cam_pos_src;
    u16 slot_count;
    s32 has_aura;
    s32 drop_roll;
    s32 drop_rate;
    s16 drop_item;
    s32 should_reset;
    s32 byte_idx;
    s32 rumble_step;
    s32 rumble_power;
    s32 i;

    slot_count = stage_control->active_slots;
    has_aura = (player_render_work.aura_flag != 0);

    for (i = 0; i < (s32)slot_count; i++) {
        slot = &active_actor_slots[i];
        if ((slot->status.bytes[2] & 0x80U) != 0) {
            continue;
        }
        actor = slot->actor;
        if ((s32)(actor->config->parity_flags & 1U) != (s32)game_work_state.actor_update_parity) {
            continue;
        }
        if (slot->active_flag == 0 || slot->slot_id == 0) {
            continue;
        }
        if (ui_update_actor_range_and_model_flag(slot) == 0) {
            entity_step_controller(slot);
        }
    }

    for (i = 0; i < (s32)slot_count; i++) {
        slot = &active_actor_slots[i];
        if (slot->active_flag == 0) {
            continue;
        }
        actor = slot->actor;
        if (slot->slot_id != 0) {
            if (slot->poison_timer != 0) {
                slot->poison_timer--;
                if (((u16)slot->poison_timer & 0x3FU) == 0) {
                    slot->damage_accum += 2;
                }
            }
            if (slot->stun_timer != 0) {
                slot->stun_timer--;
            }
            if (slot->cam_lock_timer != 0) {
                slot->cam_lock_timer--;
                if (slot->cam_lock_timer == 0) {
                    if (!has_aura || (actor->model->flags & 8U) != 0) {
                        cam_pos_src = game_camera.pos;
                    } else {
                        cam_pos_src = ui_actor_cam_fallback_pos;
                    }
                    slot->cam_pos_ptr = cam_pos_src;
                    slot->cam_rot_ptr = game_camera.rot;
                    Vector_Copy(slot->cam_pos, cam_pos_src);
                    Vector_Copy(slot->cam_rot, game_camera.rot);
                }
            }
            if (slot->effect_timer_a != 0) {
                slot->effect_timer_a--;
            }
            if (slot->effect_timer_b != 0) {
                slot->effect_timer_b--;
            }
            if (slot->damage_clear_timer != 0) {
                slot->damage_accum = 0;
                slot->damage_clear_timer--;
            }
            if (slot->anim_lock_timer != 0) {
                slot->anim_lock_timer--;
            }
            if (ui_update_actor_range_and_model_flag(slot) != 0) {
                continue;
            }
            if ((slot->status.raw & 0x00C00000ULL) == 0) {
                actor->flags &= 0xFFEFU;
                if (slot->damage_accum != 0) {
                    if ((s32)slot->damage_accum >= (s32)slot->hp) {
                        slot->hp = 0;
                        if (slot->exp_flag > 0) {
                            player_award_enemy_exp(actor->model);
                        }
                    } else {
                        slot->hp = (s16)((u16)slot->hp - slot->damage_accum);
                    }
                    actor->hit_flash_timer = 0x20;
                }
            }
        }

        if ((slot->status.bytes[2] & 0x80U) == 0) {
            if (actor->hit_flash_timer != 0) {
                actor->hit_flash_timer--;
                if (actor->hit_flash_timer <= 0) {
                    actor->hit_flash_timer = 0;
                }
            }
            continue;
        }

        actor->flags |= 0x10U;
        actor->flags2 |= 0x40U;
        if (actor->death_timer == 0 || actor->death_timer == 0x10) {
            config = actor->config;
            if (actor->death_timer == 0) {
                drop_rate = (s32)config->drop_rate_a;
                drop_item = config->drop_item_a;
            } else {
                drop_rate = (s32)config->drop_rate_b;
                drop_item = config->drop_item_b;
            }
            drop_roll = rand() % 256;
            if ((game_work_state.mode_flags & 8U) != 0) {
                drop_roll /= 2;
            }
            if (drop_roll < drop_rate) {
                Vector_Copy(drop_pos, actor->pos);
                drop_rot[0] = 0.0f;
                drop_rot[1] = actor->rot[1];
                drop_rot[2] = 0.0f;
                drop_pos[1] -= actor->height * 0.5f;
                entity_spawn_prop_drop(drop_item, 1, drop_pos, drop_rot);
            }
        }

        actor->death_timer++;
        if (actor->death_timer >= 0x81) {
            actor->death_timer = 0x80;
            actor->flags = (u16)((actor->flags | 4U) & 0xFFEFU);
        }
    }

    for (i = 0; i < (s32)slot_count; i++) {
        slot = &active_actor_slots[i];
        should_reset = 0;
        if (slot->active_flag != 0) {
            actor = slot->actor;
            if ((slot->status.bytes[2] & 0x80U) != 0) {
                config = actor->config;
                switch (config->despawn_mode) {
                case 0:
                    Vector_Subtract(cam_delta, config->spawn_pos, game_camera.pos);
                    if (actor->range_sq < (((cam_delta[0] * cam_delta[0]) + (cam_delta[2] * cam_delta[2])) * 0.25f)) {
                        should_reset = 1;
                    }
                    break;
                case 2:
                    byte_idx = i >> 3;
                    stage_entity_spawn_flags[(current_stage_id << 5) + byte_idx] |= (u8)(1U << (i - (byte_idx * 8)));
                    break;
                case 3:
                    if (slot->respawn_timer != 0) {
                        slot->respawn_timer--;
                        should_reset = 1;
                    }
                    break;
                default:
                    break;
                }
            }
            if (should_reset != 0) {
                ui_w29_g_reset_actor_and_update_range((UiW29GActorSlot *)slot, (UiW29GActor *)actor);
            }
        }
    }

    game_work_state.hp_damage_pending += game_work_state.hp_damage_step;
    if (game_work_state.clock_pause_b == 0) {
        if (game_work_state.damage_flash_timer == 0 && (s16)game_work_state.hp_damage_pending != 0) {
            game_work_state.damage_flash_timer = 0x20;
            if (player_render_work.rumble_timer == 0) {
                player_render_work.rumble_timer = 0x20;
                rumble_step = ((s16)game_work_state.hp_damage_pending * 4) + 0x10;
                rumble_power = (rumble_step * rumble_step) >> 4;
                if (rumble_power >= 0x2001) {
                    rumble_power = 0x2000;
                }
                player_render_work.rumble_power = (s16)rumble_power;
            }
        }
        game_work_state.cur_hp = (s16)((u16)game_work_state.cur_hp - game_work_state.hp_damage_pending);
    }

    if (game_work_state.cur_hp <= 0) {
        if ((game_work_state.mode_flags & 0x20U) != 0 && player_render_work.death_mode == 0) {
            sound_ops_a_play_se_simple(0x21, 0x3C007F);
            game_work_state.cur_hp = (s16)game_work_state.max_hp;
            ring_owned_counts[0x28]--;
            game_work_state.cur_mp = game_work_state.max_mp;
            if (game_work_state.equipped_rings[5] == 0x28U) {
                game_work_state.equipped_rings[5] = 0;
            } else {
                for (i = 6; i < 0xA; i++) {
                    if (game_work_state.equipped_rings[i] == 0x28U) {
                        game_work_state.equipped_rings[i] = 0;
                        break;
                    }
                }
            }
            game_work_state.area_mode_state = 6;
            game_work_state.revive_fx_timer = 0x20;
            game_work_state.area_mode_timer = 0;
            core_recalc_equipped_ring_flags();
        } else {
            game_work_state.cur_hp = 0;
            player_render_work.death_seq_counter++;
        }
    }

    if (player_render_work.death_seq_counter != 0) {
        game_work_state.area_mode_state = 3;
        if (player_render_work.death_seq_counter == 1) {
            if (player_render_work.death_mode == 0) {
                sound_ops_a_play_se_simple(0x1E, 0x3C007F);
            } else if (player_render_work.death_mode == 1) {
                sound_ops_a_play_se_simple(0x20, 0x3C007F);
            } else if (player_render_work.death_mode == 2) {
                sound_ops_a_play_se_simple(0x1F, 0x3C007F);
            }
            game_work_state.area_mode_timer = 0;
            Sound_FadeOutAndStopAll();
        }
    }
}
