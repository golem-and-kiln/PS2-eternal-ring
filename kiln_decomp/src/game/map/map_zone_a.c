/* Map heal spell A initializer (0x00191440 - 0x001914A4). */
#include "common.h"
#include "map/map_zone_a.h"

void map_zone_a_heal_init_a(MapZoneASpell *spell) {
    effect_w29_b_set_spell_faction(spell, 0);
    if (menu_spell_find_matching_slot(spell) != NULL) {
        spell->active = 0;
        return;
    }
    spell->timer = 0x30;
    spell->active_flag = 0;
    sound_ops_a_play_se_simple(0x203, 0x3C006C);
    map_heal_spawn_particles();
}
