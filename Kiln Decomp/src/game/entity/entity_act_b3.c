/* Particle pool clearing helpers (0x00129ED8 - 0x00129F74). */
#include "common.h"
#include "entity/entity_act_b.h"

void entity_act_b_clear_owner_particles(s32 owner_id) {
    EntityActBParticle *particle;
    s32 remaining;

    particle = menu_spell_slots;
    remaining = 0x1FF;
    do {
        remaining--;
        if (particle->active_id != 0 && particle->owner_id == owner_id) {
            particle->timer = 0;
            particle->active_id = 0;
        }
        particle++;
    } while (remaining >= 0);
}

void entity_act_b_clear_particle_pool_b(void) {
    EntityActBEffectSlot *slot;
    EntityActBEffectSlot *end;

    entity_particle_pool_b_flag = 0;
    slot = memory_work_buf_primary;
    end = slot + 0x200;
    do {
        Memory_ZeroWords(slot, 0x24);
        slot++;
    } while (slot < end);
}
