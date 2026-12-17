/* Bolt and lightning spell lifecycle helpers. */
#ifndef ER_EFFECT_EFFECT_W32_C_H
#define ER_EFFECT_EFFECT_W32_C_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    s32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    s32 phase_timer; /* 0x1C */
    void *target;    /* 0x20 */
    u8 pad_24[0x2C]; /* 0x24 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[2];    /* 0x79 */
    s8 se_slot;      /* 0x7B */
    u8 pad_7C[0x24]; /* 0x7C */
} __attribute__((aligned(8))) EffectW32CSpell;

typedef void (*EffectW32CStateFunc)(EffectW32CSpell *spell);

extern EffectW32CStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern EffectW32CStateFunc effect_lightning_state_funcs[];
extern u32 game_frame_counter;

extern void Sound_StopOrFadeSeSlot(s32 slot_index, s32 fade);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);
extern s32 effect_check_spell_hit(EffectW32CSpell *spell, s32 param, f32 scale);
extern void effect_w45_a_offset_pos_by_rot(EffectW32CSpell *spell, f32 radius);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(EffectW32CSpell *spell);
extern void ring_slash_emit_crescent_wake(EffectW32CSpell *spell);

void effect_w32_c_bolt_spell_init(EffectW32CSpell *spell);
void effect_w32_c_bolt_spell_update(EffectW32CSpell *spell);
void effect_w32_c_lightning_clear(EffectW32CSpell *spell);
void effect_w32_c_lightning_update(EffectW32CSpell *spell);

#endif
