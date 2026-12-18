/* Map object creature AI state callbacks and behavior helpers. */
#ifndef ER_MAP_MAP_W30_B_H
#define ER_MAP_MAP_W30_B_H

#include "common.h"

typedef struct {
    u8 pad_00[0xE0]; /* 0x00 */
    void *model;     /* 0xE0 */
} MapW30BActor;

typedef struct MapW30BCtrl MapW30BCtrl;
typedef void (*MapW30BActionFn)(MapW30BCtrl *ctrl, MapW30BActor *actor);
typedef void (*MapW30BUpdateFn)(MapW30BCtrl *ctrl, MapW30BActor *actor);
typedef void (*MapW30BHitFn)(MapW30BCtrl *ctrl);
typedef void (*MapW30BDieFn)(MapW30BCtrl *ctrl);

struct MapW30BCtrl {
    MapW30BActor *actor;       /* 0x000 */
    u8 pad_04[0x0A];           /* 0x004 */
    s8 aim_enabled;            /* 0x00E */
    s8 track_target;           /* 0x00F */
    s32 action_param;          /* 0x010 */
    u8 pad_14[0x10];           /* 0x014 */
    s32 action_timer;          /* 0x024 */
    u8 pad_28[4];              /* 0x028 */
    MapW30BActionFn action_fn; /* 0x02C */
    s32 sub_counter;           /* 0x030 */
    u8 pad_34[0x14];           /* 0x034 */
    s32 aim_yaw;               /* 0x048 */
    u8 pad_4C[0x20];           /* 0x04C */
    s16 step_timer;            /* 0x06C */
    s16 step_state;            /* 0x06E */
    u8 pad_70[4];              /* 0x070 */
    s16 wait_limit;            /* 0x074 */
    u8 pad_76[0x4A];           /* 0x076 */
    MapW30BUpdateFn on_update; /* 0x0C0 */
    MapW30BHitFn on_hit_a;     /* 0x0C4 */
    MapW30BHitFn on_hit_b;     /* 0x0C8 */
    MapW30BDieFn on_die;       /* 0x0CC */
    u8 pad_D0[0x60];           /* 0x0D0 */
    f32 *target_pos;           /* 0x130 */
};

void map_w30_b_nop(void);
void map_w30_b_init(MapW30BCtrl *ctrl);
void map_w30_b_special_action(MapW30BCtrl *ctrl, MapW30BActor *actor);
void map_w30_b_attack_action(MapW30BCtrl *ctrl);
void map_w30_b_on_hit(MapW30BCtrl *ctrl);
void map_w30_b_on_die(MapW30BCtrl *ctrl);

#endif
