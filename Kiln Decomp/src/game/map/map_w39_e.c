/* Orb creature sweep attack state machine handler (0x00152AC8 - 0x00152B88). */
#include "common.h"
#include "map/map_w39_e.h"

extern void effect_orb_choose_mode(MapW39ECtrl *ctrl);
extern void effect_orb_set_linked_param(MapW39ECtrl *ctrl, f32 value);
extern void effect_orb_steer_hover(MapW39ECtrl *ctrl, MapW39EActor *actor);
extern f32 entity_act_d_sin_quarter_turn(s32 step, s32 total);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void *entity_spawn_actor_spell(MapW39ECtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);
extern s32 enemy_w48_f_set_linked_progress(MapW39ECtrl *ctrl, f32 scale);

void map_w39_e_orb_sweep_attack(MapW39ECtrl *ctrl, MapW39EActor *actor) {
    effect_orb_steer_hover(ctrl, actor);
    switch (ctrl->step_state) {
        case 0:
            ctrl->linked = entity_spawn_actor_spell(ctrl, 0xA9, 0, actor->pos, actor->rot);
            if (ctrl->linked == NULL) {
                return;
            }
            ctrl->action_timer = entity_rand_range(0x96, 0xB4);
            ctrl->step_state++;
            /* fallthrough */
        case 1:
            effect_orb_set_linked_param(ctrl, actor->rot[1]);
            if (enemy_w48_f_set_linked_progress(ctrl, entity_act_d_sin_quarter_turn(ctrl->step_timer, ctrl->action_timer)) != 0) {
                effect_orb_choose_mode(ctrl);
            }
            break;
    }
}
