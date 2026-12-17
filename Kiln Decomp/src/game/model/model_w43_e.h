/* Model approach and pursuit step state machine (0x00139EE0). */
#ifndef ER_MODEL_MODEL_W43_E_H
#define ER_MODEL_MODEL_W43_E_H

#include "common.h"

typedef struct {
    u8 pad_00[0x8C]; /* 0x000 */
    u16 bone0_state; /* 0x08C */
} ModelW43ESkeleton;

typedef struct {
    u8 pad_00[0xE0];             /* 0x000 */
    ModelW43ESkeleton *skeleton; /* 0x0E0 */
} ModelW43EActor;

typedef struct {
    u8 pad_00[0x6C]; /* 0x000 */
    s16 step_timer;  /* 0x06C */
    s16 step_state;  /* 0x06E */
} ModelW43ECtrl;

void model_w43_e_approach_step(ModelW43ECtrl *ctrl, ModelW43EActor *target);

extern f32 model_approach_init_speed;
extern f32 model_w43_e_approach_accel;
extern f32 model_approach_max_speed;

#endif
