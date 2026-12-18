/* Player homing flight, sky barrage strike, healing ring, and nova burst spell handlers. */
#ifndef ER_PLAYER_PLAYER_SKY_HEAL_SPELLS_H
#define ER_PLAYER_PLAYER_SKY_HEAL_SPELLS_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} PlayerSkyHealVec4;

typedef union {
    u64 raw;
    struct {
        s32 life;
        s32 fade;
    } words;
} PlayerSkyParticleTag;

typedef struct {
    PlayerSkyParticleTag tag; /* 0x00 */
    s32 param_08;             /* 0x08 */
    s32 param_0C;             /* 0x0C */
    s32 param_10;             /* 0x10 */
    s32 param_14;             /* 0x14 */
    s32 param_18;             /* 0x18 */
    u32 ctrl;                 /* 0x1C */
} PlayerSkyParticleCfg;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} PlayerSkyParticleAux;

typedef struct {
    s16 resist_table[0x129]; /* 0x000 */
    u8 equip_data[0x20];     /* 0x252 */
} PlayerSkyHealStats;

typedef struct {
    u16 active;                   /* 0x00 */
    u16 pad_02;                   /* 0x02 */
    u32 timer;                    /* 0x04 */
    void *owner;                  /* 0x08 */
    u32 flags;                    /* 0x0C */
    s32 max_timer;                /* 0x10 */
    s32 sub_timer;                /* 0x14 */
    s32 state;                    /* 0x18 */
    s32 phase_timer;              /* 0x1C */
    ActiveActorSlot *target;      /* 0x20 */
    ActiveActorSlot *active_slot; /* 0x24 */
    u8 pad_28[0x14];              /* 0x28 */
    f32 start_y;                  /* 0x3C */
    u8 pad_40[0x10];              /* 0x40 */
    f32 pos[4];                   /* 0x50 */
    f32 rot[4];                   /* 0x60 */
    union {
        s32 kind;
        const s16 *element_powers;
    } kind_data;                  /* 0x70 */
    u8 *meta;                     /* 0x74 */
    s8 active_flag;               /* 0x78 */
    u8 pad_79[2];                 /* 0x79 */
    s8 se_slot;                   /* 0x7B */
    u8 pad_7C[0x24];              /* 0x7C */
} __attribute__((aligned(8))) PlayerSkyHealSpell;

typedef void (*PlayerSkyHealStateFn)(PlayerSkyHealSpell *spell);

extern PlayerSkyHealStats sound_player_base_stats;
extern u8 *spell_def_table;
extern PlayerSkyParticleCfg effect_particle_params;
extern PlayerSkyParticleAux effect_particle_extra;
extern f32 effect_last_spawn_pos[];
extern PlayerSkyHealStateFn effect_spell_state_funcs[];
extern const PlayerSkyHealVec4 effect_scale_one_vec4;
extern const PlayerSkyHealVec4 effect_color_128_vec4;
extern const PlayerSkyHealVec4 map_spell_default_color;
extern const PlayerSkyHealVec4 player_homing_trail_scale_vec4;
extern const PlayerSkyHealVec4 map_sky_burst_scale_vec4;
extern const f64 player_nova_orb_scale_dp;
extern const f64 player_nova_spin_period_dp;
extern const f64 player_nova_spin_half_dp;
extern const f64 player_nova_pulse_period_dp;
extern const f64 player_nova_pulse_half_dp;

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern ActiveActorSlot *effect_find_nearest_target(f32 *out_dist);
extern s32 effect_check_spell_hit(PlayerSkyHealSpell *spell, s32 param, f32 scale);
extern void effect_w29_b_max_actor_mark(ActiveActorSlot *target, s32 sfx_id);
extern PlayerSkyHealSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);
extern PlayerSkyHealSpell *menu_spell_find_matching_slot(PlayerSkyHealSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void player_add_hp(s32 amount);
extern s32 libdev_calc_base_element_damage(const s16 *defender_elems, const s16 *attacker_powers);
extern void player_w35_b_emit_scatter_spark(PlayerSkyHealSpell *spell);
extern void player_w40_d_emit_beam_hit(PlayerSkyHealSpell *spell, f32 *pos, f32 *target_pos);
extern void player_emit_homing_impact_sparks(PlayerSkyHealSpell *spell);
extern void player_emit_homing_ground_sparks(PlayerSkyHealSpell *spell);
extern void player_emit_homing_burst_ring(PlayerSkyHealSpell *spell);
extern void player_emit_sky_charge_sparks(f32 *pos);
extern void ring_pillar_vfx_spawn_impact_burst(f32 *pos);
extern void ring_pillar_vfx_spawn_radial_sparks(f32 *pos);
extern void ring_pillar_vfx_emit_sky_beam(f32 *pos, u32 timer, f32 scale);
extern s32 ring_cast_d_init_target_ground_pos(PlayerSkyHealSpell *spell);
extern void ring_cast_d_snap_pos_to_ground(f32 *pos);
extern void ring_cast_d_spawn_ripple_rings(f32 *pos);
extern void ring_cast_d_spawn_shockwave_rings(f32 *pos);

void player_homing_proj_fly(PlayerSkyHealSpell *spell);
void player_sky_barrage_init(PlayerSkyHealSpell *spell);
void player_sky_barrage_drop(PlayerSkyHealSpell *spell);
void player_sky_barrage_impact(PlayerSkyHealSpell *spell);
void player_heal_ring_update(PlayerSkyHealSpell *spell);
void player_heal_ring_spawn_particles(void);
void player_nova_burst_update(PlayerSkyHealSpell *spell);

#endif
