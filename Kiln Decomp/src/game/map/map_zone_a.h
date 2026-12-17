/* Map healing, orb, and cure spell initialization and update dispatch helpers. */
#ifndef ER_MAP_MAP_ZONE_A_H
#define ER_MAP_MAP_ZONE_A_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    u8 pad_08[0x10]; /* 0x08 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x5C]; /* 0x1C */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x07]; /* 0x79 */
} MapZoneASpell;

typedef void (*MapZoneAStateFunc)(MapZoneASpell *spell);

extern MapZoneAStateFunc map_orb_spell_state_funcs[];

extern void sound_ops_a_play_se_simple(s32 param0, s32 param1);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w29_b_set_spell_faction(MapZoneASpell *spell, s32 param);
extern void map_heal_spawn_particles(void);
extern void map_heal_b_spawn_particles(void);
extern MapZoneASpell *menu_spell_find_matching_slot(MapZoneASpell *spell);

void map_zone_a_heal_init_a(MapZoneASpell *spell);
void map_zone_a_orb_update(MapZoneASpell *spell);
void map_zone_a_cure_init(MapZoneASpell *spell);
void map_zone_a_heal_init_b(MapZoneASpell *spell);

#endif
