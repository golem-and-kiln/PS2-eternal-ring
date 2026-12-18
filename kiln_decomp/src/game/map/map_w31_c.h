/* Map zone enemy behavior state handlers and ambush/no-op helpers. */
#ifndef ER_MAP_MAP_W31_C_H
#define ER_MAP_MAP_W31_C_H

#include "common.h"

typedef struct {
    u8 pad_00[0x5A]; /* 0x00 */
    u8 flags;        /* 0x5A */
    u8 pad_5B[0x11]; /* 0x5B */
    s16 step_timer;  /* 0x6C */
    s16 step_state;  /* 0x6E */
} MapW31CCtrl;

void map_w31_c_recover_push(MapW31CCtrl *ctrl);
void map_w31_c_on_wake(MapW31CCtrl *ctrl);
void map_w31_c_init_hit_react(MapW31CCtrl *ctrl);
void map_w31_c_init_burst_die(MapW31CCtrl *ctrl);
void map_w31_c_state_ambush(MapW31CCtrl *ctrl);
void map_w31_c_noop(void);

#endif
