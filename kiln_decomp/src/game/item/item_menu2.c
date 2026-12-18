/* Spell damage application helpers for actors and player. */
#include "common.h"
#include "item/item_menu.h"
#include <stdint.h>

// match: caller passes s32 amount while definition takes u16
extern void entity_w43_j_dispatch_event(MenuActorSlot *actor_slot, s32 amount);
// match: caller passes s32 spell kind in $a0 while definition reads f32 *pos
extern void effect_w29_b_init_actor_target(s32 kind, void *buf, MenuActorSlot *actor_slot);
// match: caller passes s32 spell kind in $a0 while definition reads f32 *pos
extern void effect_w29_b_init_player_target(s32 kind, void *buf);
extern void libdev_calc_actor_spell_damage(void);
extern void libdev_calc_player_spell_damage(void);

s32 menu_spell_apply_actor_damage(MenuSpellSlot *spell, MenuActorSlot *actor_slot, f32 power_scale) {
    s32 spell_faction;
    s32 is_player_cast;
    s32 damage;

    is_player_cast = 0;
    spell_faction = (spell->flags.raw & 0x300) >> 8;
    if (spell_faction == 1) {
        effect_w29_b_init_player_target(spell->kind, spell_damage_attacker_buf);
        is_player_cast = 1;
    } else if (spell_faction == 2) {
        effect_w29_b_init_actor_target(spell->kind, spell_damage_attacker_buf, actor_slot);
    }
    effect_w29_b_init_actor_target(spell->kind, spell_damage_defender_buf, actor_slot);
    libdev_calc_actor_spell_damage();
    damage = (s32)((f32)craft_preview_result.damage * power_scale);
    actor_slot->hit_damage += damage;
    entity_w43_j_dispatch_event(actor_slot, craft_preview_result.event_flags);
    if (is_player_cast != 0) {
        actor_slot->player_damage += damage;
    }
    return (u32)damage > 0;
}

s32 menu_spell_apply_player_damage(MenuSpellSlot *spell, s32 kind, f32 power_scale) {
    s32 spell_faction;
    s32 damage;

    spell_faction = (spell->flags.raw & 0x300) >> 8;
    if (spell_faction == 1) {
        effect_w29_b_init_player_target(spell->kind, spell_damage_attacker_buf);
    } else if (spell_faction == 2) {
        effect_w29_b_init_actor_target(spell->kind, spell_damage_attacker_buf, (MenuActorSlot *)(intptr_t)kind);
    }
    effect_w29_b_init_player_target(spell->kind, spell_damage_defender_buf);
    libdev_calc_player_spell_damage();
    damage = (s32)((f32)craft_preview_result.damage * power_scale);
    game_work_state.cur_hp += damage;
    return (u32)damage > 0;
}
