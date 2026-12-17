/* Player target-tracking spell burst and direction helpers. */
#ifndef ER_PLAYER_PLAYER_W37_F_H
#define ER_PLAYER_PLAYER_W37_F_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} PlayerW37FVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} PlayerW37FParticleParams;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} PlayerW37FActor;

typedef struct {
    PlayerW37FActor *actor; /* 0x00 */
    u8 pad_04[0x60];        /* 0x04 */
    s16 cur_hp;             /* 0x64 */
} PlayerW37FTarget;

typedef struct {
    u16 active;               /* 0x00 */
    u16 pad_02;               /* 0x02 */
    u32 timer;                /* 0x04 */
    void *owner;              /* 0x08 */
    u32 flags;                /* 0x0C */
    s32 max_timer;            /* 0x10 */
    s32 sub_timer;            /* 0x14 */
    s32 state;                /* 0x18 */
    u8 pad_1C[0x04];          /* 0x1C */
    PlayerW37FTarget *target; /* 0x20 */
    u8 pad_24[0x1C];          /* 0x24 */
    f32 dir[4];               /* 0x40 */
    f32 pos[4];               /* 0x50 */
    f32 vel[4];               /* 0x60 */
    u8 pad_70[0x30];          /* 0x70 */
} __attribute__((aligned(8))) PlayerW37FSpell;

extern PlayerW37FParticleParams effect_particle_params;
extern const PlayerW37FVec4 effect_color_128_vec4;
extern const PlayerW37FVec4 player_homing_trail_scale_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void player_w35_b_emit_scatter_spark(PlayerW37FSpell *spell);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void player_w37_f_burst_update(PlayerW37FSpell *spell);
s32 player_w37_f_calc_target_dir(PlayerW37FSpell *spell);

#endif
