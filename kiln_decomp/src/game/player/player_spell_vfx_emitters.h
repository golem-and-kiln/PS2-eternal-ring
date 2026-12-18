/* Player spell burst rings, lightning arcs, flare halos, turn roll, aura bursts, and rising sparks. */
#ifndef ER_PLAYER_PLAYER_SPELL_VFX_EMITTERS_H
#define ER_PLAYER_PLAYER_SPELL_VFX_EMITTERS_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} PlayerVfxVec4;

typedef union {
    u64 raw;
    struct {
        s32 life;
        s32 fade;
    } words;
} PlayerVfxParticleTag;

typedef struct {
    PlayerVfxParticleTag tag; /* 0x00 */
    s32 param_08;             /* 0x08 */
    s32 param_0C;             /* 0x0C */
    s32 param_10;             /* 0x10 */
    s32 param_14;             /* 0x14 */
    s32 param_18;             /* 0x18 */
    u32 ctrl;                 /* 0x1C */
} PlayerVfxParticleCfg;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} PlayerVfxParticleAux;

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    u8 pad_08[0x44]; /* 0x08 */
    f32 prev_yaw;    /* 0x4C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    u8 pad_70[0x30]; /* 0x70 */
} __attribute__((aligned(8))) PlayerVfxSpellSlot;

extern f32 sin_cos_table[];
extern u32 game_frame_counter;
extern PlayerVfxParticleCfg effect_particle_params;
extern PlayerVfxParticleAux effect_particle_extra;
extern const PlayerVfxVec4 effect_scale_one_vec4;
extern const PlayerVfxVec4 effect_color_128_vec4;
extern const PlayerVfxVec4 player_burst_spark_color_vec4;
extern const f64 player_flare_spin_period_dp;
extern const f64 player_flare_spin_half_dp;
extern const f64 player_flare_core_spin_period_dp;
extern const f64 player_flare_core_spin_half_dp;
extern const f64 player_aura_pitch_offset_dp;
extern const f64 player_aura_ring_pitch_span_dp;
extern const f64 player_aura_ring_pitch_base_dp;

extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void player_emit_shockwave_ring_burst(PlayerVfxSpellSlot *spell);
void player_emit_arc_lightning_bolt(PlayerVfxSpellSlot *spell, f32 *pos_a, f32 *pos_b, f32 radius);
void player_emit_flare_core_halo(f32 *pos, f32 *rot, f32 *scale_pair, f32 alpha);
void player_spell_update_turn_roll(PlayerVfxSpellSlot *spell);
void player_emit_aura_burst_particles(PlayerVfxSpellSlot *spell);
void player_emit_pillar_rising_sparks(PlayerVfxSpellSlot *spell, s32 timer);

#endif
