/* Entity hierarchy linking, controller initialization/step, and debug placement/motion viewer tools. */
#include "common.h"
#include "entity/entity_tree_step_debug.h"

EntityTreeCtrl *entity_find_root_ctrl(EntityTreeCtrl *ctrl) {
    EntityTreeCtrl *cur;

    if (ctrl == NULL) {
        return NULL;
    }
    cur = ctrl;
    while (cur->parent != NULL) {
        cur = cur->parent;
    }
    return cur;
}

void entity_attach_child(EntityTreeCtrl *parent, EntityTreeCtrl *child) {
    EntityTreeCtrl *cur;

    if (parent->child == NULL) {
        parent->child = child;
        return;
    }
    cur = parent->child;
    while (cur->sibling != NULL) {
        if (cur == child || cur->child == child) {
            return;
        }
        cur = cur->sibling;
    }
    if (cur != child) {
        cur->sibling = child;
    }
}

void entity_init_controller(EntityTreeCtrl *ctrl, EntityTreeActor *actor, u16 entity_id) {
    EntityTreeSpeciesSpec *spec = actor->spec;
    EntityTreeSpawnParams *params = actor->params;
    s32 i;

    actor->ctrl = ctrl;
    for (i = 0; i < (s32)actor->bone_count; i++) {
        EntityTreeBone *bone = &actor->bones[i];
        bone->skip_anim = 0;
        bone->anim_id = 0;
        bone->keyframe_idx = 0;
        bone->channel_mask = 1;
        bone->frame_timer = 0;
    }
    for (i = 0; i < 8; i++) {
        actor->channel_anims[i] = 0xFF;
    }
    actor->active_mask = 1;
    actor->loop_mask = 1;
    if (spec->anim_speed != 0.0f) {
        actor->anim_speed = spec->anim_speed;
    }

    ctrl->sub_index = 1;
    ctrl->entity_id = entity_id;
    ctrl->actor = actor;
    ctrl->flags = 0;
    ctrl->voice_ids[0] = 0x50;
    for (i = 0; i < 10; i++) {
        ctrl->sfx_params[i][0] = 0x7F;
        ctrl->sfx_params[i][1] = 0x3C;
    }
    Memory_ZeroWords(ctrl->mode_flags.words, 2);
    Memory_ZeroWords(ctrl->scratch_regs.words, 8);
    Memory_ZeroWords(ctrl->scratch_vecs.words, 8);

    ctrl->wait_limit = 0;
    ctrl->gravity = 0.9f;
    ctrl->sight_range = 0.0f;
    ctrl->anim_speed = 1.0f;
    ctrl->status_flags = (ctrl->status_flags & ~0x0002U) | 0x0005U;
    ctrl->mode = 0;
    ctrl->on_update = entity_act_c_step_ctrl;
    ctrl->on_damage = effect_burst_trigger;
    ctrl->step_timer = 0;
    ctrl->step_state = 0;
    ctrl->hit_state = 0;
    ctrl->step_fn = NULL;
    ctrl->prev_step_fn = NULL;
    ctrl->on_hit_a = NULL;
    ctrl->on_hit_b = NULL;
    ctrl->on_d0 = NULL;
    ctrl->on_d4 = NULL;
    ctrl->on_d8 = NULL;
    ctrl->on_dc = NULL;
    ctrl->on_die_fx = NULL;
    ctrl->on_wake = NULL;
    ctrl->event_fn = NULL;

    if (actor->extra_y == ctrl->sight_range) {
        actor->extra_y = spec->default_y;
    }
    if (actor->extra_z == ctrl->sight_range) {
        actor->extra_z = spec->default_z;
    }

    if (spec->flags & 2) {
        ctrl->flags &= ~0x02U;
    } else {
        ctrl->flags |= 0x02U;
    }
    if (spec->flags & 1) {
        ctrl->flags &= ~0x01U;
    } else {
        ctrl->flags |= 0x01U;
    }

    ctrl->height_offset = params->pos[1];
    Vector_Copy(actor->pos, params->pos);
    Vector_Copy(actor->rot, params->rot);
    Vector_Copy(actor->scale, params->scale);
    actor->scale[3] = 0.0f;
    Vector_Copy(ctrl->anchor_pos, ctrl->actor->pos);
    for (i = 0; i < 4; i++) {
        ctrl->velocity[i] = 0.0f;
    }

    ctrl->health = (s16)spec->max_health;
    ctrl->target_range = entity_default_target_ranges[entity_id];
    if (0.001f <= params->range_override) {
        ctrl->target_range.thresholds[3] = params->range_override;
    }

    for (i = 0; i < 4; i++) {
        ctrl->target_a[i] = 0.0f;
        ctrl->target_b[i] = 0.0f;
    }
    ctrl->target_pos = game_camera.pos;
    ctrl->target_rot = game_camera.rot;
    entity_w31_d_queue_step_handler(ctrl, entity_init_step_table[ctrl->entity_id]);
}

void entity_step_controller(EntityTreeCtrl *ctrl) {
    EntityTreeActor *actor;
    s32 i;

    if (ctrl->hit_state != 0) {
        if (ctrl->hit_state != 0xFFFFU) {
            ctrl->hit_state--;
        }
        if (ctrl->hit_state != 0) {
            return;
        }
        ctrl->hit_flag_b = 1;
    }
    if (ctrl->freeze_timer > 0) {
        return;
    }

    if (ctrl->health <= 0 && !(ctrl->flags & 0x40)) {
        ctrl->flags |= 0x40;
        ctrl->status_flags |= 0x0002U;
        entity_w31_d_queue_step_handler(ctrl, ctrl->on_damage);
    } else if ((ctrl->hit_flag_a | ctrl->hit_flag_b) != 0 && (ctrl->status_flags & 0x000C) == 0x0004) {
        if (ctrl->skip_hit_check == 0 && !entity_act_d_is_past_anim_end(ctrl, ctrl->anim_end_frame)) {
            if (ctrl->on_wake != NULL) {
                ctrl->on_wake(ctrl, ctrl->actor);
            }
        } else {
            EntityTreeStepFn hit_handler = (ctrl->hit_flag_a != 0) ? ctrl->on_hit_a : ctrl->on_hit_b;
            if (hit_handler != NULL) {
                entity_w31_d_queue_step_handler(ctrl, hit_handler);
            }
        }
    }

    ctrl->step_timer++;
    if (ctrl->lock_target != 0) {
        ctrl->target_pos = ctrl->target_a;
        ctrl->target_rot = ctrl->target_b;
    }
    entity_mode_step_table[ctrl->mode](ctrl, ctrl->actor);

    actor = ctrl->actor;
    for (i = 0; i < 3; i++) {
        while (PI < actor->rot[i]) {
            actor->rot[i] -= TWO_PI;
        }
        while (actor->rot[i] < -PI) {
            actor->rot[i] += TWO_PI;
        }
    }
    if (ctrl->on_update != NULL) {
        ctrl->on_update(ctrl, ctrl->actor);
    }
}

void entity_debug_menu_step(EntityTreeCtrl *ctrl, EntityTreeActor *actor) {
    s32 action_idx;
    u32 i;

    (void)actor;
    if (ctrl->step_state == 0) {
        ctrl->step_state++;
    }
    action_idx = ctrl->scratch_regs.viewer.menu_index;
    debug_adjust_s32((u16)(pad_debug_buttons_pressed & pad_debug_buttons_held), PAD_DOWN, PAD_UP,
                     &action_idx, 1, 0, 4, 1);
    ctrl->scratch_regs.viewer.menu_index = action_idx;
    for (i = 0; i < 5U; i++) {
    }
    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & PAD_CIRCLE) {
        entity_w31_d_queue_step_handler(ctrl, entity_debug_menu_entries[action_idx].handler);
    }
}

void entity_debug_camera_place_step(EntityTreeCtrl *ctrl, EntityTreeActor *actor) {
    sceVu0FMATRIX rot_mat;
    f32 local_offset[4];
    f32 step_size;
    f32 min_offset;
    f32 max_offset;
    f32 wrapped_yaw;

    if (pad_debug_buttons_held & PAD_CROSS) {
        ctrl->step_state = 0;
    }
    if (ctrl->step_state == 0) {
        ctrl->step_state++;
        ctrl->scratch_vecs.cam_place.offset[0] = 0.0f;
        ctrl->scratch_vecs.cam_place.offset[1] = 0.0f;
        ctrl->scratch_vecs.cam_place.offset[2] = 500.0f;
        ctrl->scratch_vecs.cam_place.yaw_offset = 0.0f;
    }

    step_size = (pad_debug_buttons_held & PAD_SQUARE) ? 1.0f : 10.0f;
    min_offset = entity_debug_cam_offset_min;
    max_offset = entity_debug_cam_offset_max;
    debug_adjust_f32((u16)pad_debug_buttons_held, PAD_R1, PAD_L1, &ctrl->scratch_vecs.cam_place.offset[0], 0, step_size, min_offset, max_offset);
    debug_adjust_f32((u16)pad_debug_buttons_held, PAD_L2, PAD_R2, &ctrl->scratch_vecs.cam_place.offset[1], 0, step_size, min_offset, max_offset);
    debug_adjust_f32((u16)pad_debug_buttons_held, PAD_UP, PAD_DOWN, &ctrl->scratch_vecs.cam_place.offset[2], 0, step_size, min_offset, max_offset);

    local_offset[0] = ctrl->scratch_vecs.cam_place.offset[0];
    local_offset[1] = ctrl->scratch_vecs.cam_place.offset[1];
    local_offset[2] = ctrl->scratch_vecs.cam_place.offset[2];
    local_offset[3] = 0.0f;

    wrapped_yaw = game_camera.rot[1] + TWO_PI;
    wrapped_yaw = (wrapped_yaw - (f32)(s32)(wrapped_yaw / TWO_PI) * TWO_PI) - PI;
    sceVu0RotMatrixY(rot_mat, identity_matrix, wrapped_yaw);
    Vector_ApplyMatrix(actor->pos, rot_mat, local_offset);

    actor->pos[0] += game_camera.pos[0];
    actor->pos[1] += player_eye_height_offset[0];
    actor->pos[2] += game_camera.pos[2];
    actor->rot[1] = game_camera.rot[1] + ctrl->scratch_vecs.cam_place.yaw_offset;

    if (pad_debug_buttons_held & PAD_TRIANGLE) {
        entity_w31_d_turn_toward_target(ctrl, 1.0f);
    }
    while (PI < actor->rot[1]) {
        actor->rot[1] -= TWO_PI;
    }
    while (actor->rot[1] < -PI) {
        actor->rot[1] += TWO_PI;
    }
    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & PAD_CIRCLE) {
        entity_w31_d_queue_step_handler(ctrl, entity_debug_menu_step);
    }
}

s32 entity_sync_matching_entities(EntityTreeCtrl *ctrl) {
    EntityTreeCtrl *slot = active_actor_slots;
    s32 i;

    for (i = 0; i < (s32)stage_control->actor_count; i++, slot++) {
        if (slot->entity_id == ctrl->entity_id && slot != ctrl) {
            if (entity_w31_d_get_step_handler(slot) != entity_act_e_init_health) {
                entity_w31_d_call_step_handler(slot, entity_act_e_sync_entity_id);
            }
        }
    }
    return 1;
}

static inline void entity_save_viewer_camera(EntityTreeCtrl *ctrl) {
    ctrl->scratch_vecs.viewer.cam_pose[0] = game_camera.pos[0];
    ctrl->scratch_vecs.viewer.cam_pose[1] = game_camera.pos[2];
    ctrl->scratch_vecs.viewer.cam_pose[2] = game_camera.rot[0];
    ctrl->scratch_vecs.viewer.cam_pose[3] = game_camera.rot[1];
    ctrl->scratch_vecs.viewer.cam_pose[4] = game_camera.rot[2];
}

void entity_debug_motion_viewer_step(EntityTreeCtrl *ctrl, EntityTreeActor *actor) {
    EntityTreeAnimBank *anim_bank = actor->anim_bank;
    s32 anim_id;
    s32 anim_frame;
    s32 max_frame;
    s8 loop_flag;
    s8 play_flag;

    if (anim_bank->clip_count == 0) {
        return;
    }
    if (ctrl->step_state == 0) {
        ctrl->mode_flags.viewer.anim_play = 0;
        ctrl->mode_flags.viewer.anim_loop = 0;
        ctrl->mode_flags.viewer.cam_lock = 0;
        ctrl->step_state++;
        ctrl->scratch_regs.viewer.anim_id = anim_bank->default_clip;
        ctrl->scratch_regs.viewer.anim_frame = 0;
        entity_save_viewer_camera(ctrl);
        return;
    }

    anim_id = ctrl->scratch_regs.viewer.anim_id;
    loop_flag = ctrl->mode_flags.viewer.anim_loop;
    if (debug_adjust_s32((u16)(pad_buttons_pressed & (s32)pad_buttons_held), PAD_DOWN, PAD_UP,
                         &anim_id, 1, 0, anim_bank->clip_count - 1, 1) != 0) {
        ctrl->scratch_regs.viewer.anim_frame = 0;
        ctrl->scratch_regs.viewer.anim_id = anim_id;
        ctrl->mode_flags.viewer.anim_play = 0;
    }

    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & PAD_SQUARE) {
        if (ctrl->mode_flags.viewer.cam_lock != 0) {
            ctrl->mode_flags.viewer.cam_lock = 0;
        } else {
            ctrl->mode_flags.viewer.cam_lock = 1;
            entity_save_viewer_camera(ctrl);
        }
    }
    if (pad_buttons_held & PAD_SQUARE) {
        entity_save_viewer_camera(ctrl);
    }

    if ((pad_buttons_held & (u32)pad_buttons_pressed) & PAD_CIRCLE) {
        ctrl->mode_flags.viewer.anim_play = 1;
    }
    if ((pad_buttons_held & (u32)pad_buttons_pressed) & (PAD_RIGHT | PAD_LEFT)) {
        ctrl->mode_flags.viewer.anim_play = 0;
    }

    play_flag = ctrl->mode_flags.viewer.anim_play;
    if ((pad_buttons_held & (u32)pad_buttons_pressed) & PAD_TRIANGLE) {
        loop_flag = (loop_flag == 0);
    }
    ctrl->scratch_regs.viewer.anim_id = anim_id;
    ctrl->mode_flags.viewer.anim_loop = loop_flag;

    anim_frame = ctrl->scratch_regs.viewer.anim_frame;
    max_frame = anim_bank->clips[anim_id]->duration;
    if (play_flag != 0 || (pad_buttons_held & PAD_RIGHT)) {
        anim_frame++;
    } else if (pad_buttons_held & PAD_LEFT) {
        anim_frame--;
        if (anim_frame < 0) {
            anim_frame = (loop_flag != 0) ? max_frame : 0;
        }
    }
    if (max_frame < anim_frame) {
        anim_frame = (loop_flag != 0) ? 0 : max_frame;
    }
    ctrl->scratch_regs.viewer.anim_frame = anim_frame;

    entity_motion_op_b540(actor, anim_id, loop_flag);
    entity_motion_op_b5f8(actor, anim_id, anim_frame, loop_flag);
    entity_act_c_advance_ctrl(ctrl, 0);
    ctrl->actor->active_mask = 0;
}
