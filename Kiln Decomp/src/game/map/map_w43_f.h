/* Enemy ambush wait step handler. */
#ifndef ER_MAP_MAP_W43_F_H
#define ER_MAP_MAP_W43_F_H

#include "common.h"

typedef struct {
    u8 pad_00[0x6C]; /* 0x00 */
    s16 step_timer;  /* 0x6C */
    s16 step_state;  /* 0x6E */
    u8 pad_70[0x04]; /* 0x70 */
    s16 wait_limit;  /* 0x74 */
} MapW43FCtrl;

void map_w43_f_ambush_wait(MapW43FCtrl *ctrl);

#endif
