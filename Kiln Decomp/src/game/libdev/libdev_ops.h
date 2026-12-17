/* Player stats, ring synthesis, and field actor / script VM runtime operations. */
#ifndef ER_LIBDEV_LIBDEV_OPS_H
#define ER_LIBDEV_LIBDEV_OPS_H

#include "common.h"
#include "core/game.h"
#include "math/vu0.h"
#include <stdlib.h>

typedef struct {
    u8 pad_00[0x02];   /* 0x000 */
    u16 flags;         /* 0x002 */
    u8 pad_04[0x8C];   /* 0x004 */
    f32 position[4];   /* 0x090 */
    u8 pad_A0[0x70];   /* 0x0A0 */
    f32 range_sq;      /* 0x110 */
    u8 pad_114[0x8C];  /* 0x114 */
    s16 exp_reward;    /* 0x1A0 */
    u8 pad_1A2[0x4A];  /* 0x1A2 */
    s16 hit_points;    /* 0x1EC */
} FieldActorRecord;

typedef struct {
    FieldActorRecord *actor; /* 0x00 */
    u8 pad_04[0xDC];         /* 0x04 */
} FieldActorSlot;

typedef struct {
    s16 level;        /* 0x000 */
    u16 pad_02;       /* 0x002 */
    s16 cur_hp;       /* 0x004 */
    s16 max_hp;       /* 0x006 */
    s16 cur_mp;       /* 0x008 */
    s16 max_mp;       /* 0x00A */
    s32 exp;          /* 0x00C */
    u8 pad_10[0x08];  /* 0x010 */
    s32 next_exp;     /* 0x018 */
    u8 pad_1C[0x4E4]; /* 0x01C */
} PlayerBattleStats;

typedef struct {
    s16 damage;      /* 0x00 */
    u16 event_flags; /* 0x02 */
    u8 pad_04[0x2C]; /* 0x04 */
} CraftPreviewResult;

typedef struct {
    u16 script_id;    /* 0x000 */
    u8 pad_002[0xC4A]; /* 0x002 */
} ScriptVmContext;

extern f32 game_camera[];
extern CraftPreviewResult craft_preview_result;
extern ScriptVmContext script_vm_contexts[24];

extern void libdev_add_player_exp(s32 exp_gain, s32 play_se);

void libdev_noop(void);
s32 actor_update_range_flag(FieldActorSlot *slot);
void craft_clear_preview(void);
void player_award_enemy_exp(FieldActorRecord *actor);
s32 craft_roll_variant(s32 mode, s32 tier);
void player_add_hp(s32 amount);
void player_add_mp(s32 amount);
s32 script_vm_is_active(s32 slot_idx);
u32 *script_vm_skip_op(u32 *code_ptr);

#endif
