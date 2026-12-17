/* Player spell projectile AI, rotation, orb, burst, storm, and state dispatch helpers. */
#ifndef ER_PLAYER_PLAYER_ACT_H
#define ER_PLAYER_PLAYER_ACT_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    u8 pad_00[0x5A]; /* 0x00 */
    u8 flags;        /* 0x5A */
} SpellOwnerCtrl;

typedef struct {
    u8 pad_00[0x2C]; /* 0x00 */
    u8 enabled;      /* 0x2C */
} SpellOwnerMeta;

typedef struct SpellProjectile SpellProjectile;

struct SpellProjectile {
    u16 active;            /* 0x00 */
    u16 pad_02;            /* 0x02 */
    u32 timer;             /* 0x04 */
    SpellOwnerCtrl *owner; /* 0x08 */
    u32 flags;             /* 0x0C */
    s32 max_timer;         /* 0x10 */
    s32 sub_timer;         /* 0x14 */
    s32 state;             /* 0x18 */
    u32 pad_1C;            /* 0x1C */
    union {
        SpellProjectile *proj;
        ActiveActorSlot *actor_slot;
    } target;              /* 0x20 */
    u32 pad_24;            /* 0x24 */
    void *effect;          /* 0x28 */
    u8 pad_2C[0x10];       /* 0x2C */
    f32 radius;            /* 0x3C */
    f32 dir[4];            /* 0x40 */
    f32 pos[4];            /* 0x50 */
    f32 vel[4];            /* 0x60 */
    s32 kind;              /* 0x70 */
    SpellOwnerMeta *meta;  /* 0x74 */
    s8 active_flag;        /* 0x78 */
    u8 pad_79[2];          /* 0x79 */
    s8 se_slot;            /* 0x7B */
    u8 pad_7C[0x24];       /* 0x7C */
} __attribute__((aligned(8)));

void player_spell_track_update(SpellProjectile *spell);
void player_spell_rotate_dir_a(f32 *vec, f32 angle);
void player_spell_orb_init(SpellProjectile *spell);
void player_spell_orb_update(SpellProjectile *spell);
void player_spell_rotate_dir_b(f32 *vec, f32 angle);
void player_spell_burst_init(SpellProjectile *spell);
void player_spell_storm_init(SpellProjectile *spell);
void player_spell_storm_update(SpellProjectile *spell);
void player_spell_fade_color_a(SpellProjectile *spell);
void player_spell_barrage_update(SpellProjectile *spell);
void player_spell_fade_color_b(SpellProjectile *spell);
void player_spell_homing_update(SpellProjectile *spell);

extern f32 sin_cos_table[];
extern sceVu0FMATRIX view_proj_matrix_a;
#endif
