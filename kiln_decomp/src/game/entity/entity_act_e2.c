/* Entity debug health initializer (0x00132268 - 0x00132274). */
#include "common.h"
#include "entity/entity_act_e.h"

void entity_act_e_init_health(EntityActECtrl *ctrl) {
    ctrl->health = 0x7D00;
}
