/* Map drop spell state dispatcher and emerge phase. */
#include "common.h"
#include "map/map_world.h"

extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern void ring_cast_h_spawn_glow_a(MapSpellInstance *spell, f32 scale);
extern void ring_aura_fx_spawn_ground_sigil(MapSpellInstance *spell);

void map_spell_drop_update(MapSpellInstance *spell) {
    map_spell_drop_state_funcs[spell->state](spell);
}

void map_spell_drop_emerge(MapSpellInstance *spell) {
    if (spell->timer == 0x3C) {
        sound_ops_a_play_se_3d(0x206, 0x400060, spell->pos, 2560.0f);
    }
    ring_cast_h_spawn_glow_a(spell, (f32)(0x3C - spell->timer) / 60.0f);
    if (spell->timer == 1) {
        spell->timer = 0x13D;
        spell->state = 1;
        sound_ops_a_play_se_3d(0x212, 0x420058, spell->pos, 2560.0f);
        ring_aura_fx_spawn_ground_sigil(spell);
        map_spell_drop_hide_target(spell);
        map_spell_drop_offset_target(spell, 0.0f);
    }
}
