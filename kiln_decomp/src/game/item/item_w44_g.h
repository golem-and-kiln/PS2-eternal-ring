/* Item / effect timer and orb slot initialization helpers. */
#ifndef ER_ITEM_ITEM_W44_G_H
#define ER_ITEM_ITEM_W44_G_H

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
} ItemW44GParticleParams;

typedef struct {
    u8 byte_0; /* 0x00 */
} ItemW44GParticleByte;

typedef struct {
    u8 pad_00[2];    /* 0x00 */
    u8 active;       /* 0x02 */
    u8 flags;        /* 0x03 */
    u8 pad_04[8];    /* 0x04 */
    u32 timer;       /* 0x0C */
    f32 pos[4];      /* 0x10 */
    u8 pad_20[0x30]; /* 0x20 */
    s32 duration;    /* 0x50 */
    s32 spell_id;    /* 0x54 */
} ItemW44GEffect;

extern ItemW44GParticleParams effect_particle_params;

void item_w44_g_enable_effect_timer(ItemW44GEffect *effect);
void item_w44_g_reset_effect_timer(ItemW44GEffect *effect);
void item_w44_g_disable_effect_timer(ItemW44GEffect *effect);
void item_w44_g_init_orb_slot(ItemW44GEffect *effect);

#endif
