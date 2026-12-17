/* Map flyer entity movement, callback dispatch, and wing animation helpers. */
#ifndef ER_MAP_MAP_W31_I_H
#define ER_MAP_MAP_W31_I_H

#include "common.h"

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    u8 pad_40[0x10]; /* 0x40 */
    f32 rot[4];      /* 0x50 */
    u8 pad_60[0x40]; /* 0x60 */
} MapW31IBone;

typedef struct {
    MapW31IBone bones[32]; /* 0x000 */
} MapW31IModel;

typedef struct {
    u8 pad_00[0x90];     /* 0x00 */
    f32 pos[4];          /* 0x90 */
    f32 rot[4];          /* 0xA0 */
    u8 pad_B0[0x30];     /* 0xB0 */
    MapW31IModel *model; /* 0xE0 */
} MapW31IActor;

typedef struct MapW31ICtrl MapW31ICtrl;
typedef void (*MapW31ICallbackFn)(MapW31ICtrl *ctrl, MapW31IActor *actor);

struct MapW31ICtrl {
    MapW31IActor *actor;    /* 0x00 */
    u8 pad_04[0x04];        /* 0x04 */
    s8 state_a;             /* 0x08 */
    s8 state_b;             /* 0x09 */
    s8 move_state;          /* 0x0A */
    u8 pad_0B[0x19];        /* 0x0B */
    s32 move_timer;         /* 0x24 */
    s32 timer_b;            /* 0x28 */
    s32 timer_a;            /* 0x2C */
    s32 timer_c;            /* 0x30 */
    u8 pad_34[0x04];        /* 0x34 */
    MapW31ICallbackFn cb_a; /* 0x38 */
    MapW31ICallbackFn cb_b; /* 0x3C */
    MapW31ICallbackFn cb_c; /* 0x40 */
    f32 pitch_speed;        /* 0x44 */
    f32 yaw_speed;          /* 0x48 */
    f32 move_speed;         /* 0x4C */
    u8 pad_50[0x7C];        /* 0x50 */
    void *on_die;           /* 0xCC */
};

void map_w31_i_step_move_speed(MapW31ICtrl *ctrl);
void map_w31_i_ease_move_speed(MapW31ICtrl *ctrl);
void map_w31_i_set_cb_b(MapW31ICtrl *ctrl, MapW31ICallbackFn callback);
void map_w31_i_set_cb_a(MapW31ICtrl *ctrl, MapW31ICallbackFn callback);
void map_w31_i_set_cb_c(MapW31ICtrl *ctrl, MapW31ICallbackFn callback);
void map_w31_i_set_cb_c_if_changed(MapW31ICtrl *ctrl, MapW31ICallbackFn callback);
void map_w31_i_update_flyer(MapW31ICtrl *ctrl, MapW31IActor *actor);
void map_w31_i_update_wings(MapW31IActor *actor);

extern u32 game_frame_counter;
extern f32 map_flyer_cruise_move_speed;
extern f32 map_w31_i_target_speed_fast;
extern const f32 mapobj_flyer_speed_ease_max_step[];
extern const f32 map_w31_i_flyer_ease_max_step[];
extern s32 map_w31_i_wing_ping_pong_deg;
extern s32 map_flyer_wing_ping_pong_dir;
extern u32 map_w31_i_wing_last_frame;
extern f32 mapobj_flyer_wing_flap_angle;

#endif
