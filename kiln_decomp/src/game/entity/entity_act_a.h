/* Entity stage boss flag, texture scroll, VRAM shifts, and no-op hooks. */
#ifndef ER_ENTITY_ENTITY_ACT_A_H
#define ER_ENTITY_ENTITY_ACT_A_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FMATRIX mat;   /* 0x00 */
    sceVu0FVECTOR pos;   /* 0x40 */
    sceVu0FVECTOR rot;   /* 0x50 */
    sceVu0FVECTOR scale; /* 0x60 */
    u8 pad_70[0x08];     /* 0x70 */
    u8 hidden;           /* 0x78 */
    u8 pad_79[0x27];     /* 0x79 */
} EntityActABoneNode;    /* 0xA0 */

typedef struct {
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
} EntityActATexScroll;

typedef struct {
    u16 model_id;                   /* 0x000 */
    u16 flags;                      /* 0x002 */
    u16 part_count;                 /* 0x004 */
    u8 pad_06[0x4A];                /* 0x006 */
    sceVu0FMATRIX world_mat;        /* 0x050 */
    sceVu0FVECTOR pos;              /* 0x090 */
    sceVu0FVECTOR rot;              /* 0x0A0 */
    sceVu0FVECTOR scale;            /* 0x0B0 */
    u8 pad_C0[0x20];                /* 0x0C0 */
    EntityActABoneNode *part_nodes; /* 0x0E0 */
    u8 pad_E4[0x18];                /* 0x0E4 */
    EntityActATexScroll *tex_scroll;/* 0x0FC */
    u8 pad_100[0x80];               /* 0x100 */
} EntityActAModelSlot;              /* 0x180 */

extern f32 sin_cos_table[];
extern u32 game_frame_counter;
extern s32 stage_model_slots;
extern s32 stage_actor_model_slots;

extern void gs_vram_shift_down(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y);

void entity_act_a_set_boss_flag(void);
void entity_act_a_scroll_tex_and_shift_vram(void);
void entity_act_a_shift_vram_large(void);
void entity_act_a_noop_a(void);
void entity_act_a_noop_b(void);

#endif
