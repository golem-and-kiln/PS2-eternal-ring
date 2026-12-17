/* Entity step-state dispatch, wait timer, no-op callbacks, and event dispatch. */
#ifndef ER_ENTITY_ENTITY_W43_J_H
#define ER_ENTITY_ENTITY_W43_J_H

#include "common.h"

typedef struct EntityW43JCtrl EntityW43JCtrl;

typedef void (*EntityW43JStepFn)(EntityW43JCtrl *ctrl);
typedef void (*EntityW43JEventFn)(EntityW43JCtrl *ctrl, u16 event_flags);

struct EntityW43JCtrl {
    u8 pad_00[0x74];               /* 0x000 */
    s16 wait_limit;                /* 0x074 */
    u8 pad_76[0x42];               /* 0x076 */
    EntityW43JStepFn step_fn;      /* 0x0B8 */
    EntityW43JStepFn prev_step_fn; /* 0x0BC */
    u8 pad_C0[0xA4];               /* 0x0C0 */
    EntityW43JEventFn event_fn;    /* 0x164 */
};

extern s32 entity_w31_d_queue_step_handler(EntityW43JCtrl *ctrl, EntityW43JStepFn handler);
extern void entity_act_e_init_targets(EntityW43JCtrl *ctrl);

s32 entity_w43_j_run_step_and_check_changed(EntityW43JCtrl *ctrl);
s32 entity_w43_j_tick_wait_timer(EntityW43JCtrl *ctrl);
void entity_w43_j_noop_a(void);
void entity_w43_j_noop_b(void);
void entity_w43_j_dispatch_event(EntityW43JCtrl *ctrl, u16 event_flags);

#endif
