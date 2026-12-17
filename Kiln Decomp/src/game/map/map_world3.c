/* Map pillar spell state dispatcher. */
#include "common.h"
#include "map/map_world.h"

void map_spell_pillar_update(MapSpellInstance *spell) {
    map_spell_pillar_state_funcs[spell->state](spell);
}
