/* Map creature swoop and idle behavior state machine (0x00151800 - 0x00151CFC). */
#ifndef ER_MAP_MAP_W30_D_H
#define ER_MAP_MAP_W30_D_H

#include "common.h"

typedef struct {
    u8 pad_00[0x88];
    u8 visible;
    u8 pad_89[0x03];
    u16 state_id;
    u8 pad_8E[0x12];
} MapW30DBone;

typedef struct {
    MapW30DBone bones[52];
} MapW30DModel;

typedef struct {
    u8 pad_00[0xE0];
    MapW30DModel *model;
} MapW30DActor;

typedef struct {
    MapW30DActor *actor;
    u8 pad_04[0x0A];
    s8 phase;
    s8 track_target;
    u8 pad_10[0x1C];
    s32 spawn_slot;
    u8 pad_30[0x2A];
    u8 flags;
    u8 pad_5B[0x11];
    s16 step_timer;
    s16 step_state;
    union {
        u64 flags;
        struct {
            u8 pad_00[0x04];
            s16 wait_limit;
            u8 pad_06[0x02];
        } wait;
    } mode;
    u8 pad_78[0x3C];
    f32 param_b4;
    u8 pad_B8[0x08];
    void *on_update;
    u8 pad_C4[0x08];
    void *on_damage;
} MapW30DCtrl;

void map_w30_d_enter(MapW30DCtrl *ctrl);
void map_w30_d_init(MapW30DCtrl *ctrl, MapW30DActor *init_arg);
void map_w30_d_dive_reset(MapW30DCtrl *ctrl, MapW30DActor *actor);
void map_w30_d_idle_choose(MapW30DCtrl *ctrl, MapW30DActor *actor);
void map_w30_d_swoop_step(MapW30DCtrl *ctrl, MapW30DActor *actor);

extern f32 map_w30_d_init_scale_b4;
extern f32 effect_behav_emerge_turn_rate;
extern f32 map_w30_d_swoop_late_turn_rate;

#endif
