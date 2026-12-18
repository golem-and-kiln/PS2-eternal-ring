/* Player spell initialization helpers (wave 49). */
#ifndef ER_PLAYER_PLAYER_W49_H_H
#define ER_PLAYER_PLAYER_W49_H_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"

typedef struct {
    sceVu0FVECTOR vec;
} PlayerW49HVec4;

typedef struct {
    u16 active;                    /* 0x00 */
    u16 pad_02;                    /* 0x02 */
    u32 timer;                     /* 0x04 */
    void *owner;                   /* 0x08 */
    u32 flags;                     /* 0x0C */
    s32 max_timer;                 /* 0x10 */
    s32 sub_timer;                 /* 0x14 */
    s32 state;                     /* 0x18 */
    s32 phase_timer;               /* 0x1C */
    ActiveActorSlot *target_actor; /* 0x20 */
    void *active_slot;             /* 0x24 */
    u8 pad_28[0x14];               /* 0x28 */
    f32 radius;                    /* 0x3C */
    s32 dir_mode;                  /* 0x40 */
    u8 pad_44[0x0C];               /* 0x44 */
    f32 pos[4];                    /* 0x50 */
    f32 rot[4];                    /* 0x60 */
    s32 kind;                      /* 0x70 */
    s32 damage;                    /* 0x74 */
    s8 active_flag;                /* 0x78 */
    u8 pad_79[0x27];               /* 0x79 */
} __attribute__((aligned(8))) PlayerW49HSpell;

extern const PlayerW49HVec4 effect_color_128_vec4;
extern const PlayerW49HVec4 player_spell_scale_vec4;

extern ActiveActorSlot *effect_find_nearest_target(f32 *out_dist);
extern void effect_w29_b_set_active_actor_marks(s32 value);
extern void effect_w45_a_offset_pos_by_rot(PlayerW49HSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(PlayerW49HSpell *spell);
extern PlayerW49HSpell *menu_spell_find_matching_slot(PlayerW49HSpell *spell);
// match: retail callers pass dist in $f12 even though callee ignores it
extern s32 ring_cast_c_snap_target_to_ground(PlayerW49HSpell *spell, f32 dist);
// match: retail callers pass dist in $f12 even though callee ignores it
extern s32 ring_cast_h_init_target_pos_a(PlayerW49HSpell *spell, f32 dist);
// match: retail callers pass dist in $f12 even though callee ignores it
extern s32 ring_cast_h_init_target_pos_b(PlayerW49HSpell *spell, f32 dist);

void player_w49_h_spell_a_init(PlayerW49HSpell *spell);
void player_w49_h_spell_c_init(PlayerW49HSpell *spell);
void player_w49_h_spell_e_init(PlayerW49HSpell *spell);
void player_w49_h_spell_g_init(PlayerW49HSpell *spell);

#endif
