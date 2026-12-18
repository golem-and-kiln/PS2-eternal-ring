/* Spell slot allocation and init table dispatch. */
#include "common.h"
#include "effect/effect_w29_b.h"

EffectW29BSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags) {
    s32 slot_id;
    EffectW29BSpell *spell;

    spell = effect_alloc_spell_slot(&slot_id);
    if (spell == NULL) {
        menu_spell_noop_b();
        return NULL;
    } else {
        u16 active_id;

        Memory_ZeroWords(spell, 0x28);
        active_id = slot_id;
        spell->spell_id = spell_id;
        spell->flags.raw = flags;
        spell->kind = kind;
        spell->active = active_id;
        spell->target_index = -1;
        menu_spell_bind_owner(spell);
        Vector_Copy(spell->pos, pos);
        Vector_Copy(spell->rot, rot);
        effect_w29_b_dispatch_init(spell);
        return spell;
    }
}

void effect_w29_b_dispatch_init(EffectW29BSpell *spell) {
    spell_init_funcs[spell->spell_id](spell);
}
