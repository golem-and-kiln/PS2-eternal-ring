/* Wyvern boss takeoff action callback (0x00156D18 - 0x00156E03). */
#include "common.h"
#include "enemy/enemy_w46_d.h"

void enemy_w46_d_wyvern_action_takeoff(EnemyW46DCtrl *ctrl) {
    s8 phase;
    s32 timer;

    phase = ctrl->phase;
    timer = ctrl->phase_timer;
    switch (phase) {
    case 0:
        entity_play_sfx_channel(ctrl, 5, 10000.0f);
        phase = 1;
        break;
    case 1:
        if (timer >= 0xA) {
            timer = 0;
            phase = 2;
        }
        break;
    case 2:
        if (entity_act_c_blend_or_play(ctrl, 2, 0xB, timer, 0x1E, 0.08f, 0) != 0) {
            enemy_wyvern_set_action(ctrl, enemy_wyvern_action_hover);
            return;
        }
        break;
    }
    ctrl->phase = phase;
    ctrl->phase_timer = timer;
}
