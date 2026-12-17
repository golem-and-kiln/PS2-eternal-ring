/* Spark emitter initialization (0x0018C730 - 0x0018C77F). */
#include "common.h"
#include "effect/effect_w31_h.h"

void effect_w31_h_spark_emitter_init(EffectW31HSpell *spell) {
    spell->timer = 2;
    item_w44_c_copy_block64(&effect_particle_params, &spell->max_timer);
    if (spell->sub_timer <= 0) {
        spell->sub_timer = 1;
    }
    spell->active_flag = 0;
}
