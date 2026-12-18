/* Enemy ambush behavior init and idle step handlers. */
#ifndef ER_MAP_MAP_W39_G_H
#define ER_MAP_MAP_W39_G_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} MapW39GActor;

typedef struct {
    u8 pad_00[0x04];  /* 0x00 */
    u16 kind;         /* 0x04 */
    u8 pad_06[0x07];  /* 0x06 */
    s8 active_flag;   /* 0x0D */
    u8 pad_0E[0x5E];  /* 0x0E */
    s16 step_timer;   /* 0x6C */
    u8 pad_6E[0x52];  /* 0x6E */
    void *on_update;  /* 0xC0 */
    void *on_hit_a;   /* 0xC4 */
    void *on_hit_b;   /* 0xC8 */
    void *on_damage;  /* 0xCC */
} MapW39GCtrl;

void map_w39_g_init_behav(MapW39GCtrl *ctrl, void *on_damage);
s32 map_w39_g_idle_step(MapW39GCtrl *ctrl, MapW39GActor *actor);

#endif
