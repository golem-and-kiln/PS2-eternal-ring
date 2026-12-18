/* Orb slot effect update (0x0015F880 - 0x0015F953). */
#include "common.h"
#include "effect/effect_emit_c.h"

void effect_emit_c_orb_slot_update(EffectEmitCEffect *effect) {
    u32 phase;

    effect_orb_slot_handlers[effect->duration](effect);
    Vector_Copy(effect->pos, entity_altar_gem_slots[effect->hold_len].pos);
    phase = (game_frame_counter + (effect->hold_len * 0x14)) % 120U;
    effect->rot[2] = (((f32)phase / 120.0f) * 6.2831854820251465f) + -3.1415927410125732f;
}
