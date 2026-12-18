/* Player spell floor snap, camera attenuation, and target aura helpers. */
#ifndef ER_PLAYER_PLAYER_W33_D_H
#define ER_PLAYER_PLAYER_W33_D_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} PlayerW33DVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 floor_y;  /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} PlayerW33DParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} PlayerW33DParticleExtra;

typedef struct {
    f32 pos[4]; /* 0x00 */
} PlayerW33DCamera;

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4];      /* 0x090 */
    u8 pad_A0[0x74]; /* 0x0A0 */
    f32 scale_base;  /* 0x114 */
    f32 scale_alt;   /* 0x118 */
} PlayerW33DActor;

typedef struct {
    PlayerW33DActor *actor; /* 0x00 */
    u16 enemy_id;           /* 0x04 */
    u8 pad_06[0x5E];        /* 0x06 */
    s16 cur_hp;             /* 0x64 */
} PlayerW33DTarget;

typedef struct {
    u8 pad_00[0x1A2]; /* 0x000 */
    s16 max_hp;       /* 0x1A2 */
    u8 pad_1A4[0x5C]; /* 0x1A4 */
} PlayerW33DEnemyDef;

typedef struct {
    u16 active;               /* 0x00 */
    u16 pad_02;               /* 0x02 */
    u8 pad_04[0x1C];          /* 0x04 */
    PlayerW33DTarget *target; /* 0x20 */
    u8 pad_24[0x2C];          /* 0x24 */
    f32 pos[4];               /* 0x50 */
    f32 vel[4];               /* 0x60 */
} PlayerW33DSpell;

extern PlayerW33DCamera game_camera;
extern PlayerW33DParticleParams effect_particle_params;
extern PlayerW33DParticleExtra effect_particle_extra;
extern const PlayerW33DVec4 effect_scale_one_vec4;
extern const PlayerW33DVec4 effect_color_128_vec4;
extern PlayerW33DEnemyDef *enemy_def_table;

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);

void player_w33_d_emit_ring_burst(f32 *pos);
void player_w33_d_noop(void);
s32 player_w33_d_snap_target_to_floor(PlayerW33DSpell *spell);
s32 player_w33_d_snap_pos_to_floor(f32 *pos);
f32 player_w33_d_calc_cam_dist_atten(PlayerW33DSpell *spell, f32 max_dist);
f32 player_w33_d_get_target_hp_ratio(PlayerW33DSpell *spell);
void player_w33_d_emit_target_aura(PlayerW33DSpell *spell, f32 scale_factor);
f32 player_w33_d_get_target_scale(PlayerW33DSpell *spell);
s32 player_w33_d_snap_to_target_center(PlayerW33DSpell *spell);

#endif
