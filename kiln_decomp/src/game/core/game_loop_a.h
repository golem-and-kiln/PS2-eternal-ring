/* VIF1 DMA packet builders and SPR GIF tag setup. */
#ifndef ER_CORE_GAME_LOOP_A_H
#define ER_CORE_GAME_LOOP_A_H

#include "common.h"
#include <libvu0.h>

#define GAME_LOOP_A_SPR_BASE 0x70000000
#define GAME_LOOP_A_SPR ((GameLoopASpr *)GAME_LOOP_A_SPR_BASE)

typedef struct {
    u8 pad_00[0xC0]; /* 0x00 */
    f32 fog_vec[4];  /* 0xC0 */
} GameLoopADisplayEnv;

typedef struct {
    u32 words[4]; /* 0x00 */
} GameLoopAQuad;

typedef struct {
    u8 pad_00[0x90];      /* 0x00 */
    GameLoopAQuad tag_90; /* 0x90 */
} GameLoopASpr;

extern GameLoopADisplayEnv *stage_control;
extern u32 core_vif1_light_packet_buf[];
extern u32 core_vif1_matrix_packet_buf[];

extern void FlushCache(s32 mode);

void game_loop_a_set_spr_gif_tag(void);
void game_loop_a_send_vif1_light_packet(void *call_addr, sceVu0FMATRIX *view_mat, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat);
void game_loop_a_send_vif1_matrix_packet(u32 call_addr, u32 ref_addr);
void game_loop_a_noop_a(void);
void game_loop_a_noop_b(void);

#endif
