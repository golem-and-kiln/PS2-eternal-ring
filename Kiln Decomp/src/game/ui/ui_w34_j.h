/* Spell particle initializers and no-op callbacks (0x001B7D58 - 0x001B864F). */
#ifndef ER_UI_UI_W34_J_H
#define ER_UI_UI_W34_J_H

#include "common.h"

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} UiW34JParticleParams;

typedef struct {
    u16 active;        /* 0x00 */
    u16 pad_02;        /* 0x02 */
    u32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    u8 pad_1C[0x14];   /* 0x1C */
    f32 height_offset; /* 0x30 */
    u8 pad_34[0x1C];   /* 0x34 */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    s32 damage;        /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[0x27];   /* 0x79 */
} __attribute__((aligned(8))) UiW34JSpell;

extern UiW34JParticleParams effect_particle_params;

extern void item_w44_c_copy_block64(void *src, void *dst);

void ui_w34_j_spell_a_init(UiW34JSpell *spell);
void ui_w34_j_spell_b_init(UiW34JSpell *spell);
void ui_w34_j_spell_c_init(UiW34JSpell *spell);
void ui_w34_j_noop_a(void);
void ui_w34_j_noop_b(void);
void ui_w34_j_noop_c(void);
void ui_w34_j_noop_d(void);
void ui_w34_j_noop_e(void);
void ui_w34_j_noop_f(void);
void ui_w34_j_noop_g(void);
void ui_w34_j_noop_h(void);
void ui_w34_j_noop_i(void);
void ui_w34_j_noop_j(void);
void ui_w34_j_noop_k(void);
void ui_w34_j_noop_l(void);

#endif
