/* Winged map object vertical flight states and bone visibility helpers. */
#ifndef ER_MAP_MAP_W31_B_H
#define ER_MAP_MAP_W31_B_H

#include "common.h"

typedef struct {
    u8 pad_00[0x88]; /* 0x00 */
    u8 visible;      /* 0x88 */
    u8 pad_89[0x17]; /* 0x89 */
} MapW31BBone;       /* 0xA0 */

typedef struct {
    MapW31BBone bones[8];
} MapW31BModel;

typedef struct {
    u8 pad_00[0x90];     /* 0x000 */
    f32 pos[4];          /* 0x090 */
    u8 pad_A0[0x40];     /* 0x0A0 */
    MapW31BModel *model; /* 0x0E0 */
} MapW31BActor;

typedef struct MapW31BCtrl MapW31BCtrl;
typedef void (*MapW31BActionFn)(void);

struct MapW31BCtrl {
    MapW31BActor *actor;            /* 0x000 */
    u8 pad_04[0x0A];                /* 0x004 */
    s8 sub_state;                   /* 0x00E */
    s8 track_target;                /* 0x00F */
    u8 pad_10[0x18];                /* 0x010 */
    s32 phase_timer;                /* 0x028 */
    u8 pad_2C[0x18];                /* 0x02C */
    MapW31BActionFn wing_action_fn; /* 0x044 */
    u8 pad_48[0x24];                /* 0x048 */
    s16 step_timer;                 /* 0x06C */
    u8 pad_6E[0x22];                /* 0x06E */
    f32 velocity[4];                /* 0x090 */
    u8 pad_A0[0x90];                /* 0x0A0 */
    f32 *target_pos;                /* 0x130 */
};

void map_w31_b_idle_step(MapW31BCtrl *ctrl);
void map_w31_b_move_forward_step(MapW31BCtrl *ctrl, MapW31BActor *actor);
void map_w31_b_rise_step(MapW31BCtrl *ctrl, MapW31BActor *actor);
void map_w31_b_descend_step(MapW31BCtrl *ctrl, MapW31BActor *actor);
s32 map_w31_b_select_action(MapW31BCtrl *ctrl);
void map_w31_b_set_wing_bones_visible(MapW31BActor *actor, s32 visible);
void map_w31_b_set_action(MapW31BCtrl *ctrl, MapW31BActionFn action_fn);
void map_w31_b_set_action_if_changed(MapW31BCtrl *ctrl, MapW31BActionFn action_fn);
f32 map_w31_b_get_target_height_diff(MapW31BCtrl *ctrl);
void map_w31_b_nop_init(void);
void map_w31_b_approach_step(MapW31BCtrl *ctrl, MapW31BActor *actor);
void map_w31_b_nop_a(void);
void map_w31_b_nop_b(void);

extern f32 map_w31_b_descend_height_offset;
extern f32 map_w31_b_rise_height_offset;
extern f32 map_wing_descend_max_step;
extern f32 map_w31_b_rise_max_step;
extern f32 map_wing_forward_speed;
extern f32 map_w31_b_winged_turn_rate;
#endif
