/* Stage archive loading, GS VRAM upward texture scrolling, and stage entity slot setup. */
#include "common.h"
#include "core/stage_load.h"

static void core_build_slot_part_matrices(CoreStageLoadModelSlot *model) {
    s32 part_idx;

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        CoreStageLoadPartNode *part = &model->part_nodes[part_idx];

        ModelXform_BuildPartMatrix(model, part, part);
        Matrix_Multiply(part, model->world_mat, part);
    }
}

static void core_sync_placement_entry(CoreStageLoadModelSlot *model, CoreStageLoadPlacementEntry *placements) {
    u8 entry_index = model->model_info->entry_index;

    if (entry_index != 0) {
        CoreStageLoadPlacementEntry *entry = &placements[entry_index];

        if (entry->active != 0) {
            Vector_Copy(model->pos, entry->pos);
            Vector_Copy(model->rot, entry->rot);
        } else {
            entry->active = 1;
        }
    }
}

void core_gs_vram_shift_up(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y) {
    sceGsLoadImage load_img;
    sceGsStoreImage store_img;
    s32 buf_w;
    s32 copy_h;

    buf_w = width / 64;
    copy_h = height - shift_y;
    sceGsSetDefStoreImage(&store_img, (s16)vram_bp, (s16)buf_w, (s16)psm, 0, 0, (s16)width, (s16)shift_y);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, (void *)CORE_STAGE_LOAD_SPR_ADDR);
    core_gs_vram_copy_forward(vram_bp, buf_w, psm, 0, shift_y, width, copy_h, vram_bp, buf_w, psm, 0, 0);
    sceGsSetDefLoadImage(&load_img, (s16)vram_bp, (s16)buf_w, (s16)psm, 0, (s16)copy_h, (s16)width, (s16)shift_y);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, (void *)CORE_STAGE_LOAD_SPR_ADDR);
}

u8 *core_load_stage_package(s32 stage_id, u8 *arena_base) {
    CoreStageLoadPackageHeader *pkg_header = (CoreStageLoadPackageHeader *)arena_base;
    CoreStageLoadControl *stage_ctrl = (CoreStageLoadControl *)(pkg_header + 1);
    u8 *map_cursor;
    u8 *data_cursor;
    u8 *next_data;
    s32 slot_count;
    s32 prop_count;
    s32 extra_count;
    s32 actor_count;
    s32 i;
    s32 j;

    CdArchive_WaitAll();
    save_cd_read_entry(stage_id + 0x76C, arena_base, 0, 0);
    GsState_SetFogColor(0, 0, 0);
    core_wait_cd_archive_loading();

    map_cursor = arena_base + pkg_header->map_data_offset;
    memory_arena->stage_ctrl = stage_ctrl;
    memory_arena->tail_base = core_alloc_stage_model_slots(memory_arena->tail_base);

    slot_count = stage_ctrl->slot_count;
    prop_count = stage_ctrl->prop_count;
    extra_count = stage_ctrl->extra_count;
    actor_count = stage_ctrl->active_slots;
    data_cursor = (u8 *)(stage_ctrl + 1);

    for (i = 0; i < slot_count; i++) {
        CoreStageLoadPlacement *placement = &stage_ctrl->stage_placements[i];
        CoreStageLoadModelSlot *model = &memory_arena->stage_models[i];

        if (placement->model_id == 0) {
            continue;
        }

        if (model->model_id == 0) {
            next_data = gfx_bind_omd_model(data_cursor, model, 0);
            model->model_id = (u16)placement->model_id;

            if (stage_ctrl->prim_mode == 0) {
                if ((placement->flags & 0x40) != 0) {
                    core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0xC0000);
                }
            } else if ((placement->flags & 0x40) != 0) {
                core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x380000);
            } else {
                core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x180000);
            }

            for (j = i + 1; j < slot_count; j++) {
                if (stage_ctrl->stage_placements[j].model_id == placement->model_id) {
                    CoreStageLoadModelSlot *dup_model = &memory_arena->stage_models[j];

                    next_data = gfx_bind_omd_model(data_cursor, dup_model, 0);
                    dup_model->model_id = (u16)placement->model_id;
                }
            }

            if ((placement->flags & 0x30) != 0) {
                map_cursor = gfx_clone_omd_packet(map_cursor, model);
                for (j = i + 1; j < slot_count; j++) {
                    if (stage_ctrl->stage_placements[j].model_id == placement->model_id) {
                        memory_arena->stage_models[j].collision_data = model->collision_data;
                    }
                }
            }

            data_cursor = gfx_bind_hmd_model(next_data, model);
            for (j = i + 1; j < slot_count; j++) {
                if (stage_ctrl->stage_placements[j].model_id == placement->model_id) {
                    memory_arena->stage_models[j].hmd_data = model->hmd_data;
                }
            }

            if (stage_ctrl->has_linked_models != 0) {
                next_data = gfx_bind_tp2_model(data_cursor, &memory_arena->linked_stage_models[i], 0);
                for (j = i + 1; j < slot_count; j++) {
                    if (stage_ctrl->stage_placements[j].model_id == placement->model_id) {
                        next_data = gfx_bind_tp2_model(data_cursor, &memory_arena->linked_stage_models[j], 0);
                    }
                }
                data_cursor = next_data;
            }
        }

        core_bind_model_placement(model, placement);
        core_build_slot_part_matrices(model);

        if (stage_ctrl->has_linked_models != 0) {
            CoreStageLoadModelSlot *linked = model->linked_model;

            ModelXform_BuildWorldMatrixScaled(linked, model->pos, model->rot, model->scale);
            core_build_slot_part_matrices(linked);
        }
    }

    for (i = 0; i < prop_count; i++) {
        CoreStageLoadPlacement *placement = &stage_ctrl->prop_placements[i];
        CoreStageLoadModelSlot *model = &memory_arena->prop_models[i];

        if (placement->model_id == 0) {
            continue;
        }

        if (model->model_id == 0) {
            next_data = gfx_bind_omd_model(data_cursor, model, 0);
            model->model_id = (u16)placement->model_id;

            for (j = i + 1; j < prop_count; j++) {
                if (stage_ctrl->prop_placements[j].model_id == placement->model_id) {
                    CoreStageLoadModelSlot *dup_model = &memory_arena->prop_models[j];

                    next_data = gfx_bind_omd_model(data_cursor, dup_model, 0);
                    dup_model->model_id = (u16)placement->model_id;
                }
            }

            if (stage_ctrl->prim_mode == 0) {
                if ((placement->flags & 0x40) != 0) {
                    core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x80000);
                }
            }

            data_cursor = gfx_bind_hmd_model(next_data, model);
            for (j = i + 1; j < prop_count; j++) {
                if (stage_ctrl->prop_placements[j].model_id == placement->model_id) {
                    memory_arena->prop_models[j].hmd_data = model->hmd_data;
                }
            }
        }

        core_bind_model_placement(model, placement);
        core_build_slot_part_matrices(model);
    }

    for (i = 0; i < extra_count; i++) {
        CoreStageLoadPlacement *placement = &stage_ctrl->extra_placements[i];
        CoreStageLoadModelSlot *model = &memory_arena->extra_models[i];

        if (placement->model_id == 0) {
            continue;
        }

        if (model->model_id == 0) {
            next_data = gfx_bind_omd_model(data_cursor, model, 0);
            model->model_id = (u16)placement->model_id;

            for (j = i + 1; j < extra_count; j++) {
                if (stage_ctrl->extra_placements[j].model_id == placement->model_id) {
                    CoreStageLoadModelSlot *dup_model = &memory_arena->extra_models[j];

                    next_data = gfx_bind_omd_model(data_cursor, dup_model, 0);
                    dup_model->model_id = (u16)placement->model_id;
                }
            }

            data_cursor = next_data;
            if (stage_ctrl->prim_mode == 0) {
                if ((placement->flags & 0x40) != 0) {
                    core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x80000);
                }
            }
        }

        core_bind_model_placement(model, placement);
        core_build_slot_part_matrices(model);
    }

    for (i = 0; i < actor_count; i++) {
        CoreStageLoadPlacement *placement = &stage_ctrl->actor_placements[i];
        CoreStageLoadModelSlot *model = &memory_arena->actor_models[i];
        CoreStageLoadEnemyDef *enemy_def;
        s32 part_idx;

        if (placement->model_id == 0) {
            continue;
        }

        if (model->model_id == 0) {
            if (((CoreStageLoadModelBlobHeader *)data_cursor)->format_tag != -1) {
                u8 *op2_next = gfx_bind_op2_model(data_cursor, model);
                u8 *omd_next;

                model->model_id = (u16)placement->model_id;
                for (j = i + 1; j < actor_count; j++) {
                    if (stage_ctrl->actor_placements[j].model_id == placement->model_id) {
                        CoreStageLoadModelSlot *dup_model = &memory_arena->actor_models[j];

                        op2_next = gfx_bind_op2_model(data_cursor, dup_model);
                        dup_model->model_id = (u16)placement->model_id;
                    }
                }

                data_cursor = op2_next;
                omd_next = gfx_bind_omd_model_shared_parts(data_cursor, model, 1);
                if (stage_ctrl->prim_mode == 0) {
                    core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x380000);
                }
                for (j = i + 1; j < actor_count; j++) {
                    if (stage_ctrl->actor_placements[j].model_id == placement->model_id) {
                        omd_next = gfx_bind_omd_model_shared_parts(data_cursor, &memory_arena->actor_models[j], 1);
                    }
                }

                data_cursor = omd_next;
                next_data = gfx_bind_anim_pack(data_cursor, model, 1);
                for (j = i + 1; j < actor_count; j++) {
                    if (stage_ctrl->actor_placements[j].model_id == placement->model_id) {
                        CoreStageLoadModelSlot *dup_model = &memory_arena->actor_models[j];

                        next_data = gfx_bind_anim_pack(data_cursor, dup_model, 0);
                        dup_model->model_id = (u16)placement->model_id;
                    }
                }
                data_cursor = next_data;
            } else {
                u8 *omd_next = gfx_bind_omd_model(data_cursor, model, 1);

                model->model_id = (u16)placement->model_id;
                model->render_flags |= 0x8000;
                if (stage_ctrl->prim_mode == 0) {
                    core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x380000);
                }

                for (j = i + 1; j < actor_count; j++) {
                    if (stage_ctrl->actor_placements[j].model_id == placement->model_id) {
                        CoreStageLoadModelSlot *dup_model = &memory_arena->actor_models[j];

                        omd_next = gfx_bind_omd_model(data_cursor, dup_model, 1);
                        dup_model->render_flags |= 0x8000;
                        dup_model->model_id = (u16)placement->model_id;
                    }
                }

                data_cursor = omd_next;
                if ((placement->flags & 0x30) != 0) {
                    map_cursor = gfx_clone_omd_packet(map_cursor, model);
                    for (j = i + 1; j < actor_count; j++) {
                        if (stage_ctrl->actor_placements[j].model_id == placement->model_id) {
                            memory_arena->actor_models[j].collision_data = model->collision_data;
                        }
                    }
                }

                if (stage_ctrl->has_linked_models != 0) {
                    u8 *tp2_next = gfx_bind_tp2_model(data_cursor, model, 1);

                    for (j = i + 1; j < actor_count; j++) {
                        if (stage_ctrl->actor_placements[j].model_id == placement->model_id) {
                            tp2_next = gfx_bind_tp2_model(data_cursor, &memory_arena->actor_models[j], 1);
                        }
                    }
                    data_cursor = tp2_next;
                }

                next_data = gfx_bind_anim_pack(data_cursor, model, 1);
                for (j = i + 1; j < actor_count; j++) {
                    if (stage_ctrl->actor_placements[j].model_id == placement->model_id) {
                        CoreStageLoadModelSlot *dup_model = &memory_arena->actor_models[j];

                        next_data = gfx_bind_anim_pack(data_cursor, dup_model, 0);
                        dup_model->model_id = (u16)placement->model_id;
                    }
                }
                data_cursor = next_data;
            }
        }

        core_bind_model_placement(model, placement);
        for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
            CoreStageLoadPartNode *part = &model->part_nodes[part_idx];

            ModelXform_BuildPartMatrix(model, part, part);
        }
        if ((model->render_flags & 1) != 0) {
            for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
                core_propagate_part_matrix(&model->part_nodes[part_idx]);
            }
        }
        for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
            CoreStageLoadPartNode *part = &model->part_nodes[part_idx];

            Matrix_Multiply(part, model->world_mat, part);
        }

        enemy_def = &enemy_def_table[placement->enemy_def_id];
        model->enemy_def = enemy_def;
        if (enemy_def->min_scale_threshold < 0.1f) {
            model->flags |= 0x80;
        }
        model->placement_param = placement->extra_param;
        Vector_Copy(model->home_pos, placement->base_pos);
        model->radius = placement->radius_scale * model->scale[0];
        model->height = placement->height_scale * model->scale[1];
    }

    memory_arena->script_base = data_cursor;
    data_cursor += pkg_header->tex_table_offset;
    memory_arena->tex_table_ptr = data_cursor;
    data_cursor = Texture_UploadTable(data_cursor, 1);
    memory_arena->tex_end_ptr = data_cursor;
    data_cursor = Texture_UploadTable(data_cursor, 0);

    if (stage_ctrl->has_vram_pair_chunk != 0) {
        tex_ops_a_store_vram_pair(0);
        memory_arena->vram_buf_b = data_cursor;
        data_cursor = (u8 *)Texture_UploadChunk((char *)data_cursor, 0);
    }

    if (stage_ctrl->has_overlay_model != 0) {
        data_cursor = gfx_bind_tp2_model(data_cursor, &stage_env_overlay_model, 0);
    }

    if (stage_id == 0x5A) {
        memory_arena->stage_5a_end = data_cursor;
    }

    for (i = 0; i < CORE_STAGE_RELOC_COUNT; i++) {
        stage_ctrl->reloc_offsets[i] += (u32)(u64)arena_base;
    }

    return map_cursor;
}

void core_init_stage_entities(s32 stage_id) {
    CoreStageLoadModelSlot *stage_models;
    CoreStageLoadModelSlot *prop_models;
    CoreStageLoadModelSlot *actor_models;
    f32 eye_y;
    s32 i;

    (void)stage_id;
    memory_arena->tail_base = core_init_stage_lighting_env(memory_arena->tail_base);

    stage_control = memory_arena->stage_ctrl;
    stage_model_slots = (s32)(s64)memory_arena->stage_models;
    stage_prop_model_slots = (s32)(s64)memory_arena->prop_models;
    stage_actor_model_slots = (s32)(s64)memory_arena->actor_models;
    script_extra_model_slots = (s32)(s64)memory_arena->extra_models;
    stage_linked_model_slots = memory_arena->linked_stage_models;
    stage_actor_linked_slots = memory_arena->linked_actor_models;

    libdev_init_script_vm((u32 *)memory_arena->script_base);
    Vector_Copy(game_camera.pos, save_camera_anchor.vec0);
    Vector_Copy(game_camera.rot, save_camera_anchor.vec1);

    eye_y = game_camera.pos[1] + player_render_work.height;
    player_render_work.target_floor_y = eye_y;
    player_render_work.eye_height_offset = eye_y;

    stage_models = (CoreStageLoadModelSlot *)(s64)stage_model_slots;
    for (i = 0; i < (s32)stage_control->slot_count; i++) {
        stage_models[i].linked_model = &stage_linked_model_slots[i];
    }

    prop_models = (CoreStageLoadModelSlot *)(s64)stage_prop_model_slots;
    for (i = 0; i < (s32)stage_control->prop_count; i++) {
        core_sync_placement_entry(&prop_models[i], stage_prop_placements);
    }

    actor_models = (CoreStageLoadModelSlot *)(s64)stage_actor_model_slots;
    for (i = 0; i < (s32)stage_control->active_slots; i++) {
        actor_models[i].linked_model = &stage_actor_linked_slots[i];
        core_sync_placement_entry(&actor_models[i], stage_actor_placements);
    }
}
