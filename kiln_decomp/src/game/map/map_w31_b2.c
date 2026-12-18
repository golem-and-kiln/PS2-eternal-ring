/* Winged map object approach step and idle callback stubs (0x0014DA78 - 0x0014DAC8). */
#include "common.h"
#include "map/map_w31_b.h"

extern void entity_actor_move_forward(MapW31BActor *actor, f32 speed);
extern f32 entity_w31_d_turn_toward_target(MapW31BCtrl *ctrl, f32 speed);

void map_w31_b_nop_init(void) {
}

void map_w31_b_approach_step(MapW31BCtrl *ctrl, MapW31BActor *actor) {
    entity_w31_d_turn_toward_target(ctrl, 40.0f);
    entity_actor_move_forward(actor, 0.1f);
}

void map_w31_b_nop_a(void) {
}

void map_w31_b_nop_b(void) {
}
