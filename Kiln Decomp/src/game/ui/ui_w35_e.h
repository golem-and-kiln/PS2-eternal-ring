/* Spell no-op callbacks and ring B emitter (0x001B7B10 - 0x001B7D57). */
#ifndef ER_UI_UI_W35_E_H
#define ER_UI_UI_W35_E_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} UiW35EVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} UiW35EParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} UiW35EParticleExtra;

typedef struct {
    u16 active;        /* 0x00 */
    u16 pad_02;        /* 0x02 */
    u32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    u8 pad_1C[0x34];   /* 0x1C */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    s32 damage;        /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[0x27];   /* 0x79 */
} __attribute__((aligned(8))) UiW35ESpell;

extern UiW35EParticleParams effect_particle_params;
extern UiW35EParticleExtra effect_particle_extra;
extern const UiW35EVec4 effect_color_127_64_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_w29_b_set_spell_faction(UiW35ESpell *spell, s32 param);

void ui_w35_e_noop_a(void);
void ui_w35_e_noop_b(void);
void ui_w35_e_noop_c(void);
void ui_w35_e_noop_d(void);
void ui_w35_e_noop_e(void);
void ui_w35_e_noop_f(void);
void ui_w35_e_noop_g(void);
void ui_w35_e_noop_h(void);
void ui_w35_e_noop_i(void);
void ui_w35_e_noop_j(void);
void ui_w35_e_noop_k(void);
void ui_w35_e_noop_l(void);
void ui_w35_e_noop_m(void);
void ui_w35_e_noop_n(void);
void ui_w35_e_ring_b_init(UiW35ESpell *spell);
void ui_w35_e_ring_b_update(UiW35ESpell *spell);

#endif
