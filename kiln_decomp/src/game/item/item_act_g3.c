/* Particle pool allocation and particle velocity/position initializers. */
#include "common.h"
#include "item/item_act_g.h"

void item_act_g_spawn_particles(s32 count, s32 type, ItemActGVec4 *pos, s32 extra_0, s32 extra_1, s32 extra_2, s32 extra_3) {
    s32 i;
    s32 slot_idx;
    ItemActGParticle *particle;

    particle = item_particle_pool;
    for (i = 0; i < count; i++) {
        for (slot_idx = 0; slot_idx < 0x800; slot_idx++, particle++) {
            if (particle->active_id == 0) {
                particle->type = type;
                particle->active_id = slot_idx + 1;
                particle->pos = *pos;
                particle->extra_0 = extra_0;
                particle->extra_1 = extra_1;
                particle->extra_2 = extra_2;
                particle->extra_3 = extra_3;
                item_particle_init_funcs[type](particle);
                break;
            }
        }
        if (slot_idx == 0x800) {
            while (1) {
                printf("%s", (const char *)str_particle_over_error);
            }
        }
    }
}

void item_act_g_init_particle_vel(ItemActGParticle *particle) {
    particle->timer = 0x3C;
    particle->vel[0] = 6.0f - (((f32)rand() * 12.0f) * RAND_SCALE);
    particle->vel[1] = (((f32)rand() * 12.0f) * RAND_SCALE) + 6.0f;
    particle->vel[2] = 6.0f - (((f32)rand() * 12.0f) * RAND_SCALE);
}

void item_act_g_init_particle_scatter(ItemActGParticle *particle) {
    particle->vel[0] = particle->pos.x;
    particle->vel[1] = particle->pos.y;
    particle->vel[2] = particle->pos.z;
    particle->pos.x += 1024.0f - (((f32)rand() * 2048.0f) * RAND_SCALE);
    particle->pos.y += 1024.0f - (((f32)rand() * 2048.0f) * RAND_SCALE);
    particle->pos.z += 1024.0f - (((f32)rand() * 2048.0f) * RAND_SCALE);
    particle->timer = 0x30;
    particle->pos.w = 1.0f;
}

void item_act_g_init_particle_drift(ItemActGParticle *particle) {
    particle->pos.x += 64.0f - (((f32)rand() * 128.0f) * RAND_SCALE);
    particle->pos.z += 64.0f - (((f32)rand() * 128.0f) * RAND_SCALE);
    particle->timer = 0x3C;
}
