/* Map cure/heal B and sky/pillar spell burst effects, flashes, and particle emitters. */
#ifndef ER_MAP_MAP_SPELL_BURST_FX_H
#define ER_MAP_MAP_SPELL_BURST_FX_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} MapBurstVfxVec4;

typedef struct {
    u16 active;             /* 0x00 */
    u16 pad_02;             /* 0x02 */
    u32 timer;              /* 0x04 */
    void *owner;            /* 0x08 */
    u32 flags;              /* 0x0C */
    s32 max_timer;          /* 0x10 */
    s32 sub_timer;          /* 0x14 */
    s32 state;              /* 0x18 */
    s32 phase_timer;        /* 0x1C */
    u8 pad_20[0x30];        /* 0x20 */
    f32 pos[4];             /* 0x50 */
    f32 rot[4];             /* 0x60 */
    const s16 *elem_powers; /* 0x70 */
    s32 damage;             /* 0x74 */
    s8 active_flag;         /* 0x78 */
    u8 pad_79[0x27];        /* 0x79 */
} __attribute__((aligned(8))) MapBurstSpellEffect;

typedef union {
    u64 raw;
    struct {
        s32 life;
        s32 fade;
    } life_fade;
    struct {
        s32 low;
        s32 high;
    } words;
} MapBurstParticleHeader;

typedef struct {
    MapBurstParticleHeader hdr; /* 0x00 */
    s32 param_08;               /* 0x08 */
    s32 param_0C;               /* 0x0C */
    s32 param_10;               /* 0x10 */
    s32 param_14;               /* 0x14 */
    s32 param_18;               /* 0x18 */
    u32 ctrl;                   /* 0x1C */
} MapBurstParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} MapBurstParticleExtra;

typedef struct {
    s16 resist_table[0x129]; /* 0x000 */
    u8 equip_data[0x20];     /* 0x252 */
} MapBurstPlayerBaseStats;

extern MapBurstPlayerBaseStats sound_player_base_stats;
extern MapBurstParticleParams effect_particle_params;
extern MapBurstParticleExtra effect_particle_extra;
extern const MapBurstVfxVec4 effect_scale_one_vec4;
extern const MapBurstVfxVec4 effect_color_128_vec4;
extern const MapBurstVfxVec4 map_spell_default_color;
extern const MapBurstVfxVec4 map_sky_burst_scale_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);
extern s32 libdev_calc_base_element_damage(const s16 *defender_elems, const s16 *attacker_powers);
extern void player_add_hp(s32 amount);
extern void menu_spell_clear_extra(MapBurstSpellEffect *spell);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern void ring_pillar_vfx_emit_spin_ring(MapBurstSpellEffect *spell, f32 fade_in, f32 progress);
extern void ring_pillar_vfx_spawn_ground_core(MapBurstSpellEffect *spell);
extern void ring_cast_d_spawn_aura_pulse(MapBurstSpellEffect *spell, f32 scale_factor);
extern void map_spell_pillar_hide_target(MapBurstSpellEffect *spell);
extern void map_spell_pillar_sync_target(MapBurstSpellEffect *spell);

void map_cure_b_spawn_burst_particles(void);
void map_cure_b_update_flash(MapBurstSpellEffect *spell);
void map_heal_b_spell_update(MapBurstSpellEffect *spell);
void map_heal_b_spawn_particles(void);
void map_spell_sky_burst(MapBurstSpellEffect *spell);
void map_spell_pillar_beam_step(MapBurstSpellEffect *spell);

#endif
