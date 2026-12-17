/* Entity target-band dispatchers, height check, and ID helpers. */
#ifndef ER_ENTITY_ENTITY_W41_B_H
#define ER_ENTITY_ENTITY_W41_B_H

#include "common.h"

typedef struct EntityW41BCtrl EntityW41BCtrl;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} EntityW41BActor;

typedef struct {
    f32 max_y;         /* 0x00 */
    f32 max_angle;     /* 0x04 */
    f32 thresholds[4]; /* 0x08 */
} EntityW41BTargetRange;

typedef void (*EntityW41BStepFn)(EntityW41BCtrl *ctrl, EntityW41BActor *actor);

struct EntityW41BCtrl {
    EntityW41BActor *actor;             /* 0x000 */
    u16 entity_id;                      /* 0x004 */
    u8 pad_06[0x4E];                    /* 0x006 */
    f32 max_height;                     /* 0x054 */
    u8 pad_58[0x60];                    /* 0x058 */
    EntityW41BStepFn step_fn;           /* 0x0B8 */
    u8 pad_BC[0x7C];                    /* 0x0BC */
    EntityW41BTargetRange target_range; /* 0x138 */
};

s32 entity_w41_b_pick_band_value(EntityW41BCtrl *ctrl, s32 val0, s32 val1, s32 val2, s32 val3, s32 val4);
EntityW41BStepFn entity_w41_b_set_band_step_handler(EntityW41BCtrl *ctrl, EntityW41BStepFn fn0, EntityW41BStepFn fn1, EntityW41BStepFn fn2, EntityW41BStepFn fn3, EntityW41BStepFn fn4);
EntityW41BStepFn entity_w41_b_call_band_handler(EntityW41BCtrl *ctrl, EntityW41BStepFn fn0, EntityW41BStepFn fn1, EntityW41BStepFn fn2, EntityW41BStepFn fn3, EntityW41BStepFn fn4);
EntityW41BStepFn entity_w41_b_change_band_step_handler(EntityW41BCtrl *ctrl, EntityW41BStepFn fn0, EntityW41BStepFn fn1, EntityW41BStepFn fn2, EntityW41BStepFn fn3, EntityW41BStepFn fn4);
s32 entity_w41_b_is_at_or_above_max_height(EntityW41BCtrl *ctrl);
u16 entity_w41_b_get_entity_id(EntityW41BCtrl *ctrl);
s32 entity_w41_b_has_entity_id(EntityW41BCtrl *ctrl, s32 target_id);

#endif
