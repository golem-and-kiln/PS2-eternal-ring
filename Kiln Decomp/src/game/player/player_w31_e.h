/* Player screen flash and homing spell initialization helpers. */
#ifndef ER_PLAYER_PLAYER_W31_E_H
#define ER_PLAYER_PLAYER_W31_E_H

#include "common.h"

typedef struct {
    u8 pad_00[0x198];    /* 0x000 */
    s32 screen_fx_timer; /* 0x198 */
} PlayerW31ERenderWork;

typedef struct PlayerW31ESpell PlayerW31ESpell;

struct PlayerW31ESpell {
    u16 active;              /* 0x00 */
    u16 pad_02;              /* 0x02 */
    u32 timer;               /* 0x04 */
    void *owner;             /* 0x08 */
    u32 flags;               /* 0x0C */
    s32 max_timer;           /* 0x10 */
    s32 sub_timer;           /* 0x14 */
    s32 state;               /* 0x18 */
    u32 pad_1C;              /* 0x1C */
    PlayerW31ESpell *target; /* 0x20 */
    u32 pad_24;              /* 0x24 */
    void *effect;            /* 0x28 */
    u8 pad_2C[0x10];         /* 0x2C */
    f32 radius;              /* 0x3C */
    f32 dir[4];              /* 0x40 */
    f32 pos[4];              /* 0x50 */
    f32 vel[4];              /* 0x60 */
    s32 kind;                /* 0x70 */
    void *meta;              /* 0x74 */
    s8 active_flag;          /* 0x78 */
    u8 pad_79[0x27];         /* 0x79 */
} __attribute__((aligned(8)));

extern PlayerW31ERenderWork player_render_work;

extern void effect_w45_a_offset_pos_by_rot(PlayerW31ESpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(PlayerW31ESpell *spell);
extern PlayerW31ESpell *player_spell_find_nearest_homing_target(PlayerW31ESpell *self, s32 team);
extern void effect_w29_b_set_spell_faction(PlayerW31ESpell *spell, s32 faction);
extern PlayerW31ESpell *menu_spell_find_matching_slot(PlayerW31ESpell *spell);
extern s32 sound_ops_a_play_se_3d(s32 se_id, s32 packed_param, f32 *pos, f32 range);
extern s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);

void player_w31_e_screen_flash_init(PlayerW31ESpell *spell);
void player_w31_e_homing_spell_init(PlayerW31ESpell *spell);

#endif
