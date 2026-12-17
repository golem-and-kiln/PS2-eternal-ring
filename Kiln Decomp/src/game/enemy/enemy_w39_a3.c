/* Particle effect scatter step handler (0x0015BA28 - 0x0015BAA3). */
#include "common.h"
#include "enemy/enemy_w39_a.h"

void enemy_w39_a_step_scatter(EnemyW39AEffect *effect) {
    if (effect->variant-- > 0) {
        f32 next_scale = effect->scale[2] + ((effect->drag - effect->scale[0]) * 0.5f);

        effect->scale[2] = next_scale;
        effect->scale[1] = next_scale;
        effect->scale[0] = next_scale;
        return;
    }

    if (effect->mode != 0) {
        item_particle_scatter_burst_spawn(effect);
    } else {
        item_particle_bounce_fade_step(effect);
    }
}
