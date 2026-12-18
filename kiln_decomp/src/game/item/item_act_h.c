/* Particle position and timer update helpers. */
#include "common.h"
#include "item/item_act_h.h"

void item_act_h_step_particle_lerp(ItemActHParticle *particle) {
    f32 cur_x;
    f32 cur_y;
    f32 cur_z;

    cur_x = particle->pos_x;
    cur_y = particle->pos_y;
    cur_z = particle->pos_z;
    particle->timer -= 2;
    particle->pos_x = cur_x + ((particle->target_x - cur_x) / 30.0f);
    particle->pos_y = cur_y + ((particle->target_y - cur_y) / 30.0f);
    particle->pos_z = cur_z + ((particle->target_z - cur_z) / 30.0f);
}

void item_act_h_step_particle_fall(ItemActHParticle *particle) {
    particle->timer -= 2;
    particle->pos_y -= 4.0f;
}
