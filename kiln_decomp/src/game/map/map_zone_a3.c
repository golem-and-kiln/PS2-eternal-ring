/* Map cure spell initializer (0x00191DC8 - 0x00191E10). */
#include "common.h"
#include "map/map_zone_a.h"

void map_zone_a_cure_init(MapZoneASpell *spell) {
    effect_w29_b_set_spell_faction(spell, 0);
    if (menu_spell_find_matching_slot(spell) != NULL) {
        spell->active = 0;
        return;
    }
    spell->active_flag = 0;
    spell->timer = 0x6E;
}
