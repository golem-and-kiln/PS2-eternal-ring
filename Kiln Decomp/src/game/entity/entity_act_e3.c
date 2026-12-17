/* Entity debug motion stub, sound test, and transform tuner (0x00132340 - 0x001325E4). */
#include "common.h"
#include "entity/entity_act_e.h"

void entity_act_e_debug_motion_stub(EntityActECtrl *ctrl, EntityActEActor *actor) {
    entity_debug_motion_viewer_step(ctrl, actor);
}

void entity_act_e_debug_sound_test(EntityActECtrl *ctrl) {
    s32 sound_idx;
    EntityActESoundField *field;
    u32 i;
    s32 buttons;

    if (ctrl->step_state == 0) {
        ctrl->play_flag = 0;
        ctrl->step_state++;
        ctrl->sound_index = 0;
    }
    sound_idx = ctrl->sound_index;
    debug_adjust_s32(pad_debug_buttons_held & pad_debug_buttons_pressed, 0x40, 0x10, &sound_idx, 1, 0, 5, 1);
    ctrl->sound_index = sound_idx;
    field = &entity_debug_sound_fields[sound_idx];
    debug_adjust_s32(pad_debug_buttons_held, 0x20, 0x80, field->target, field->step, field->min_val, field->max_val, 1);
    i = 0;
    do {
        i++;
    } while (i < 6U);
    buttons = (*(volatile s32 *)&pad_debug_buttons_held) & (*(volatile s32 *)&pad_debug_buttons_pressed);
    if (buttons & 0x8000) {
        sound_ops_a_play_se_3d(entity_debug_sound_test_sfx_id, (debug_sound_test_tone << 0x10) | debug_sound_test_volume, ctrl->actor->pos, (f32)entity_debug_se_range);
        return;
    }
    if (buttons & 0x2000) {
        sound_ops_a_play_se_simple(entity_debug_sound_test_sfx_id, (debug_sound_test_tone << 0x10) | debug_sound_test_volume);
    }
}

void entity_act_e_debug_transform_tuner(EntityActECtrl *ctrl, EntityActEActor *actor) {
    f32 rad_scale = 3.1415927410125732f;

    entity_tuner_fields[0].target = &actor->pos[0];
    entity_tuner_fields[1].target = &actor->pos[1];
    entity_tuner_fields[2].target = &actor->pos[2];
    entity_tuner_fields[6].target = &actor->scale[0];
    entity_debug_rot_x_deg = (actor->rot[0] * 180.0f) / rad_scale;
    entity_debug_tuner_rot_y_deg = (actor->rot[1] * 180.0f) / rad_scale;
    entity_debug_tuner_rot_z_deg = (actor->rot[2] * 180.0f) / rad_scale;
    entity_tuner_fields[7].target = &actor->scale[1];
    entity_tuner_fields[8].target = &actor->scale[2];
    entity_tuner_fields[9].target = &actor->extra_y;
    entity_tuner_fields[10].target = &actor->extra_z;
    debug_tune_f32_default(entity_tuner_fields, 0xB);
    actor->rot[0] = (entity_debug_rot_x_deg * rad_scale) / 180.0f;
    actor->rot[1] = (entity_debug_tuner_rot_y_deg * rad_scale) / 180.0f;
    actor->rot[2] = (entity_debug_tuner_rot_z_deg * rad_scale) / 180.0f;
    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & 0x4000) {
        entity_w31_d_queue_step_handler(ctrl, entity_debug_menu_step);
    }
}
