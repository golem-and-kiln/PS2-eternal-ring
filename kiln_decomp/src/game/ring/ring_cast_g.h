/* Ring cast spell initialization and state dispatchers. */
#ifndef ER_RING_RING_CAST_G_H
#define ER_RING_RING_CAST_G_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x20]; /* 0x1C */
    f32 radius;      /* 0x3C */
    u8 pad_40[0x38]; /* 0x40 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) RingCastGSpell;

typedef void (*RingCastGStateFunc)(RingCastGSpell *spell);

extern RingCastGStateFunc ring_shard_burst_state_funcs[];
extern RingCastGStateFunc ring_cast_g_spell_b_state_funcs[];

extern void effect_w45_a_offset_pos_by_rot(RingCastGSpell *spell, f32 radius);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(RingCastGSpell *spell);

void ring_cast_g_spell_a_init(RingCastGSpell *spell);
void ring_cast_g_spell_a_update(RingCastGSpell *spell);
void ring_cast_g_spell_b_init(RingCastGSpell *spell);
void ring_cast_g_spell_b_update(RingCastGSpell *spell);
void ring_cast_g_spell_c_init(RingCastGSpell *spell);

#endif
