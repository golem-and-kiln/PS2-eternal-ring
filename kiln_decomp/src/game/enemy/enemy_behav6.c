/* Enemy stalker death fade state (0x00148EE8 - 0x00148F3F). */
#include "common.h"
#include "enemy/enemy_behav.h"

extern void entity_act_e_deactivate(void *ctrl);

void enemy_stalker_die_fade(EnemyBehavCtrl *ctrl, EnemyBehavActor *target) {
    switch (ctrl->step_state) {
    case 0:
        target->anim_flags &= ~1;
        ctrl->wait_limit = 0x1E;
        ctrl->step_state += 1;
        break;
    case 1:
        if (--ctrl->wait_limit < 0) {
            entity_act_e_deactivate(ctrl);
        }
        break;
    }
}
