/* Map spell effect dispatch, target sync, and fade helpers. */
#ifndef ER_MAP_MAP_WORLD_H
#define ER_MAP_MAP_WORLD_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} MapSpellVec4;

typedef struct {
    u8 pad_00[0xE8];
    u16 flags;
} MapSpellActor;

typedef struct {
    u8 pad_00[0x04];
    MapSpellActor *actor;
    u8 pad_08[0x0C];
    f32 pos_y;
} MapSpellTarget;

typedef struct {
    u8 pad_00[0x04];
    u32 timer;
    u8 pad_08[0x10];
    s32 state;
    u8 pad_1C[0x04];
    MapSpellTarget *target;
    MapSpellTarget *active_slot;
    u8 pad_28[0x14];
    f32 param_a;
    f32 param_b;
    u8 pad_44[0x0C];
    f32 pos[4];
    f32 rot[4];
    u8 pad_70[0x08];
    s8 done_flag;
    u8 pad_79[0x02];
    s8 se_slot;
} MapSpellInstance;

typedef void (*MapSpellStateFunc)(MapSpellInstance *spell);

void map_spell_sky_update(MapSpellInstance *spell);
void map_spell_sky_fade(MapSpellInstance *spell);

void map_spell_pillar_update(MapSpellInstance *spell);
void map_spell_pillar_fade(MapSpellInstance *spell);
void map_spell_pillar_hide_target(MapSpellInstance *spell);
void map_spell_pillar_sync_target(MapSpellInstance *spell);

void map_spell_drop_update(MapSpellInstance *spell);
void map_spell_drop_emerge(MapSpellInstance *spell);
void map_spell_drop_flash(MapSpellInstance *spell);
void map_spell_drop_fade(MapSpellInstance *spell);
void map_spell_drop_hide_target(MapSpellInstance *spell);
void map_spell_drop_offset_target(MapSpellInstance *spell, f32 offset_y);

void map_spell_vortex_update(MapSpellInstance *spell);
void map_spell_vortex_charge(MapSpellInstance *spell);
void map_spell_vortex_fade(MapSpellInstance *spell);

extern MapSpellStateFunc map_spell_sky_state_funcs[];
extern MapSpellStateFunc map_spell_pillar_state_funcs[];
extern MapSpellStateFunc map_spell_drop_state_funcs[];
extern const MapSpellVec4 effect_color_128_vec4;
extern MapSpellStateFunc map_spell_vortex_snare_funcs[];
extern const MapSpellVec4 map_spell_vortex_charge_color_vec4;

#endif
