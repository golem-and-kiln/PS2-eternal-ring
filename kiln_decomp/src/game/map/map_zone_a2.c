/* Map orb spell state dispatcher (0x00191908 - 0x0019194C). */
#include "common.h"
#include "map/map_zone_a.h"

void map_zone_a_orb_update(MapZoneASpell *spell) {
    effect_w33_c_find_spell_target();
    map_orb_spell_state_funcs[spell->state](spell);
}
