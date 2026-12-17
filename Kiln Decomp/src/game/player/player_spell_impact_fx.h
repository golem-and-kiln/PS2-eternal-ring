/* Player pillar dust, homing impact/ground/burst sparks, sky charge sparks, and burst flash emitters. */
#ifndef ER_PLAYER_PLAYER_SPELL_IMPACT_FX_H
#define ER_PLAYER_PLAYER_SPELL_IMPACT_FX_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} PlayerImpactVec4;

typedef union {
    u64 raw;
    struct {
        s32 life;
        s32 fade;
    } words;
} PlayerImpactParticleTag;

typedef struct {
    PlayerImpactParticleTag tag; /* 0x00 */
    s32 param_08;                /* 0x08 */
    s32 param_0C;                /* 0x0C */
    s32 param_10;                /* 0x10 */
    s32 param_14;                /* 0x14 */
    s32 param_18;                /* 0x18 */
    u32 ctrl;                    /* 0x1C */
} PlayerImpactParticleCfg;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} PlayerImpactParticleAux;

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    u8 pad_08[0x48]; /* 0x08 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    u8 pad_70[0x30]; /* 0x70 */
} __attribute__((aligned(8))) PlayerImpactSpellSlot;

extern f32 sin_cos_table[];
extern PlayerImpactParticleCfg effect_particle_params;
extern PlayerImpactParticleAux effect_particle_extra;
extern const PlayerImpactVec4 effect_color_128_vec4;
extern const PlayerImpactVec4 player_spell_scale_vec4;
extern const PlayerImpactVec4 player_pillar_scale_two_vec4;
extern const PlayerImpactVec4 player_homing_trail_scale_vec4;
extern const PlayerImpactVec4 map_sky_burst_scale_vec4;
extern const PlayerImpactVec4 player_burst_flash_scale_vec4;
extern const PlayerImpactVec4 player_burst_flash_color_vec4;

extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void player_emit_pillar_ground_dust(f32 *pos);
void player_emit_homing_impact_sparks(PlayerImpactSpellSlot *spell);
void player_emit_homing_ground_sparks(PlayerImpactSpellSlot *spell);
void player_emit_homing_burst_ring(PlayerImpactSpellSlot *spell);
void player_emit_sky_charge_sparks(f32 *pos);
void player_emit_pillar_burst_flash(PlayerImpactSpellSlot *spell);

#endif
