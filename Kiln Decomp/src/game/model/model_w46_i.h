/* Sentinel alert reaction, beam attack state, and beam alpha helper. */
#ifndef ER_MODEL_MODEL_W46_I_H
#define ER_MODEL_MODEL_W46_I_H

#include "common.h"

typedef struct {
    u8 pad00[0xA0]; /* 0x000 */
    f32 rot[4]; /* 0x0A0 */
} ModelW46IActor;

typedef struct {
    u8 pad00[0x4C]; /* 0x00 */
    f32 alpha; /* 0x4C */
    u8 pad50[0x14]; /* 0x50 */
    f32 yaw; /* 0x64 */
} ModelW46IBeam;

typedef struct {
    ModelW46IActor *actor; /* 0x000 */
    u8 pad04[0x0A]; /* 0x004 */
    s8 turn_side; /* 0x00E */
    s8 sub_phase; /* 0x00F */
    u8 pad10[0x38]; /* 0x010 */
    ModelW46IBeam *beam; /* 0x048 */
    u8 pad4C[0x20]; /* 0x04C */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    u8 pad70[0x04]; /* 0x070 */
    s16 wait_timer; /* 0x074 */
} ModelW46ICtrl;

void model_w46_i_sentinel_beam(ModelW46ICtrl *ctrl, ModelW46IActor *target);
void model_w46_i_sentinel_on_alert(ModelW46ICtrl *ctrl);
s32 model_w46_i_sentinel_set_beam_alpha(ModelW46ICtrl *ctrl, f32 alpha);

#endif
