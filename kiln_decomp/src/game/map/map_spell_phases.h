/* Map pillar, drop, and vortex spell state phase handlers. */
#ifndef ER_MAP_MAP_SPELL_PHASES_H
#define ER_MAP_MAP_SPELL_PHASES_H

#include "common.h"
#include "map/map_world.h"

extern const MapSpellVec4 effect_color_255_128_vec4;
extern f32 effect_last_spawn_pos[];

extern void Vector_Copy(void *dst, void *src);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);
extern void Sound_StopOrFadeSeSlot(s32 slot_index, s32 fade);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);
extern s32 effect_check_spell_hit(MapSpellInstance *spell, s32 param, f32 scale);
extern void ring_cast_d_spawn_aura_pulse(MapSpellInstance *spell, f32 scale_factor);
extern void ring_cast_d_spawn_pillar_burst(MapSpellInstance *spell);
extern void ring_cast_d_spawn_swirl_particle(MapSpellInstance *spell, f32 radius);
extern void ring_cast_h_spawn_glow_a(MapSpellInstance *spell, f32 color_scale);
extern void ring_cast_h_spawn_orb_a(MapSpellInstance *spell, f32 *color);
extern void ring_cast_h_spawn_rings_a(MapSpellInstance *spell);
extern void ring_spell_snare_release_target(MapSpellInstance *spell);
extern void player_emit_pillar_burst_flash(MapSpellInstance *spell);
extern void ring_pillar_vfx_spawn_homing_bolt(MapSpellInstance *spell, s32 angle_offset);
extern void ring_aura_fx_emit_crescent_pair(MapSpellInstance *spell);
extern void ring_aura_fx_spawn_slash_sparks(MapSpellInstance *spell);
extern void ring_aura_fx_spawn_ring_burst(MapSpellInstance *spell);
extern void map_vortex_emit_core_glow(MapSpellInstance *spell, f32 param_a, f32 param_b, f32 scale);
extern void map_vortex_emit_orbit_sparks(MapSpellInstance *spell);

void map_spell_pillar_swirl(MapSpellInstance *spell);
void map_spell_pillar_impact(MapSpellInstance *spell);
void map_spell_pillar_flash(MapSpellInstance *spell);
void map_spell_drop_descend(MapSpellInstance *spell);
void map_spell_vortex_ascend(MapSpellInstance *spell);
void map_spell_vortex_burst(MapSpellInstance *spell);
void map_spell_vortex_dissipate(MapSpellInstance *spell);

#endif
