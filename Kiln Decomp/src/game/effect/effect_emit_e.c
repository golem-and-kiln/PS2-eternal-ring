/* Orb emitter cleanup and no-op stubs (0x0018A468 - 0x0018A487). */
#include "common.h"
#include "effect/effect_emit_e.h"

void effect_emit_e_orb_cleanup_a(EffectEmitESpell *spell) {
    spell->active_flag = 0;
}

void effect_emit_e_orb_noop_a(void) {
}

void effect_emit_e_orb_cleanup_b(EffectEmitESpell *spell) {
    spell->active_flag = 0;
}

void effect_emit_e_orb_noop_b(void) {
}
