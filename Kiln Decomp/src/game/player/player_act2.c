/* Player orb spell initialization and update handlers. */
#include "common.h"
#include "player/player_act.h"

extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern SpellProjectile *menu_spell_find_matching_slot(SpellProjectile *spell);
extern void effect_w45_a_offset_pos_by_rot(SpellProjectile *spell, f32 speed);
extern void effect_w46_e_bind_spell_target(SpellProjectile *spell);
extern SpellProjectile *player_spell_find_nearest_orb_target(SpellProjectile *self, s32 team);
extern void ring_cast_e_detonate_target(SpellProjectile *spell);
extern void ring_cast_e_orbit_follow_b(SpellProjectile *spell, s32 param);
extern void ring_seal_emit_linked_orbs(SpellProjectile *spell);
// match: caller omits SpellProjectile * arg, passing spell implicitly in $a0
extern s32 player_w40_c_check_target_hit(void);

void player_spell_orb_init(SpellProjectile *spell) {
    SpellProjectile *preset;

    sound_ops_a_play_se_3d(0x206, 0x3C006C, spell->pos, 2560.0f);
    preset = menu_spell_find_matching_slot(spell);
    if (preset != NULL) {
        *spell = *preset;
        preset->active = 0;
        spell->timer = 0x2D0;
        return;
    }
    effect_w45_a_offset_pos_by_rot(spell, 48.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->radius = 48.0f;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->active_flag = 0;
    spell->timer = 0x30C;
    spell->max_timer = 0x30C;
    spell->target.proj = player_spell_find_nearest_orb_target(spell, 2);
}

void player_spell_orb_update(SpellProjectile *spell) {
    u32 team;
    s32 step_result;
    s32 next_team;
    SpellOwnerCtrl *owner;

    team = (spell->flags & 0x300) >> 8;
    step_result = player_w40_c_check_target_hit();
    ring_cast_e_orbit_follow_b(spell, step_result);
    if (step_result == 2) {
        ring_cast_e_detonate_target(spell);
    }
    ring_seal_emit_linked_orbs(spell);
    switch (team) {
        case 1:
            next_team = 2;
            spell->target.proj = player_spell_find_nearest_orb_target(spell, next_team);
            break;
        case 2:
            owner = spell->owner;
            if (owner == NULL) {
                spell->active = 0;
            } else if ((owner->flags & 0x80) != 0) {
                spell->active = 0;
            } else {
                next_team = 1;
                spell->target.proj = player_spell_find_nearest_orb_target(spell, next_team);
            }
            break;
    }
}
