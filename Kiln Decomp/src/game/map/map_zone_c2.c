/* Map zone C beam attack state handler (0x00150400 - 0x001505F7). */
#include "common.h"
#include "map/map_zone_c.h"

extern void effect_beam_set_mode(MapZoneCCtrl *ctrl, s32 mode);
extern void effect_beam_play_voice(MapZoneCCtrl *ctrl, s32 index, s32 param_a);
extern void effect_beam_recover(MapZoneCCtrl *ctrl);
extern s32 entity_act_c_blend_or_play(MapZoneCCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(MapZoneCActor *actor, s32 channel, s32 anim_id);
extern f32 entity_act_d_sin_quarter_turn(s32 step, s32 total);
extern s32 entity_ctrl_get_target_band(MapZoneCCtrl *ctrl);
extern void entity_free_voice(MapZoneCCtrl *ctrl, s32 stop_flag);
// match: caller passes s32 args and ignores return value to match original codegen
extern void entity_w30_e_spawn_aimed_spell_at_offset(MapZoneCCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 offset_y, f32 offset_xz);
extern s32 entity_w31_d_queue_step_handler(MapZoneCCtrl *ctrl, void *handler);

void map_zone_c_beam_attack(MapZoneCCtrl *ctrl, MapZoneCActor *actor) {
    f32 blend_speed;

    switch (ctrl->step_state) {
    case 0:
        effect_beam_set_mode(ctrl, 1);
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        blend_speed = 0.3f;
        if (entity_act_c_blend_or_play(ctrl, 2, 8, ctrl->step_timer, 0xA, blend_speed, 0) != 0) {
            ctrl->track_target = 1;
        }
        if ((entity_act_c_blend_or_play(ctrl, 0, 8, ctrl->step_timer, 0x14, blend_speed, 0) != 0) &&
            (entity_act_c_is_anim_finished(actor, 0, 8) != 0)) {
            effect_beam_set_mode(ctrl, 2);
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        ctrl->move_speed = entity_act_d_sin_quarter_turn(ctrl->step_timer, 0x28);
        if (entity_act_c_blend_or_play(ctrl, 2, 0xA, ctrl->step_timer, 0x28, 0.1f, 0) != 0) {
            effect_beam_play_voice(ctrl, 3, ((s32)map_zone_c_beam_voice_program << 16) | 0x7F);
            ctrl->step_state += 1;
        }
        break;
    case 3:
        if (entity_ctrl_get_target_band(ctrl) == 4) {
            entity_free_voice(ctrl, 1);
            entity_w31_d_queue_step_handler(ctrl, effect_beam_recover);
        } else if (ctrl->step_timer >= 2) {
            ctrl->step_timer = 0;
            entity_w30_e_spawn_aimed_spell_at_offset(ctrl, 0xA7, 0, ctrl->actor->bones[9].mat[3], 0.0f, 0.0f);
        }
        break;
    }
}
