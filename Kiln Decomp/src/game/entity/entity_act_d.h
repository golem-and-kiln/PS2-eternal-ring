/* Entity parent helpers, trig/angle utilities, mode setup, and hierarchy lookup. */
#ifndef ER_ENTITY_ENTITY_ACT_D_H
#define ER_ENTITY_ENTITY_ACT_D_H

#include "common.h"

typedef struct EntityActDCtrl EntityActDCtrl;
typedef struct EntityActDActor EntityActDActor;

typedef struct {
    u8 pad_00[0x19E]; /* 0x000 */
    s16 max_frame;    /* 0x19E */
} EntityActDAnimData;

struct EntityActDActor {
    u8 pad_00[0x11C];              /* 0x000 */
    EntityActDAnimData *anim_data; /* 0x11C */
    u8 pad_120[0x60];              /* 0x120 */
};                                 /* 0x180 */

struct EntityActDCtrl {
    EntityActDActor *actor;  /* 0x000 */
    u16 entity_id;           /* 0x004 */
    u8 pad_06[0x55];         /* 0x006 */
    u8 mode;                 /* 0x05B */
    u8 pad_5C[0x10];         /* 0x05C */
    u16 step_timer;          /* 0x06C */
    s16 step_state;          /* 0x06E */
    u8 pad_70[0x78];         /* 0x070 */
    EntityActDCtrl *parent;  /* 0x0E8 */
    EntityActDCtrl *child;   /* 0x0EC */
    EntityActDCtrl *sibling; /* 0x0F0 */
    u8 pad_F4[0x8C];         /* 0x0F4 */
};                           /* 0x180 */

u16 entity_act_d_get_parent_id(EntityActDCtrl *ctrl);
s32 entity_act_d_has_parent_id(EntityActDCtrl *ctrl, s32 target_id);
s32 entity_act_d_rand_percent(void);
f32 entity_act_d_sin_quarter_turn(s32 step, s32 total);
f32 entity_act_d_sin_half_turn(s32 step, s32 total);
f32 entity_act_d_abs_angle_diff(f32 angle_a, f32 angle_b);
f32 entity_act_d_abs_turn_step(f32 *value, f32 target, f32 rate);
f32 entity_act_d_wrap_angle_add(f32 angle, f32 delta);
void entity_act_d_set_mode(EntityActDCtrl *ctrl, u8 mode);
s32 entity_act_d_is_past_anim_end(EntityActDCtrl *ctrl, s16 frame);
EntityActDCtrl *entity_act_d_find_first_child(EntityActDCtrl *parent, EntityActDCtrl *ctrls, s32 count);

#endif
