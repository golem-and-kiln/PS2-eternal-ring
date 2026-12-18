/* Effect activation and timer reset helpers (0x0015D210 - 0x0015D27B). */
#include "common.h"
#include "item/item_w44_g.h"

void item_w44_g_enable_effect_timer(ItemW44GEffect *effect) {
    u32 mask;

    effect->timer = 2;
    effect->active = 1;
    mask = ((ItemW44GParticleByte *)&effect_particle_params)->byte_0 | ~1;
    effect->flags &= mask;
}

void item_w44_g_reset_effect_timer(ItemW44GEffect *effect) {
    effect->timer = 2;
}

void item_w44_g_disable_effect_timer(ItemW44GEffect *effect) {
    u32 mask;

    effect->timer = 2;
    effect->active = 0;
    mask = ((ItemW44GParticleByte *)&effect_particle_params)->byte_0 | ~1;
    effect->flags &= mask;
}
