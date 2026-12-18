/* Entity combat advance and push recovery step handlers. */
#ifndef ER_ENTITY_ENTITY_W37_E_H
#define ER_ENTITY_ENTITY_W37_E_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} EntityW37EActor;

typedef struct {
    EntityW37EActor *actor; /* 0x000 */
    u8 pad_04[0x0A];        /* 0x004 */
    s8 phase;               /* 0x00E */
    u8 pad_0F[0x5D];        /* 0x00F */
    s16 step_timer;         /* 0x06C */
    s16 step_state;         /* 0x06E */
    u8 pad_70[0x20];        /* 0x070 */
    f32 velocity[4];        /* 0x090 */
    u8 pad_A0[0x90];        /* 0x0A0 */
    f32 *target_pos;        /* 0x130 */
} EntityW37ECtrl;

void entity_w37_e_combat_advance(EntityW37ECtrl *ctrl, EntityW37EActor *actor);
void entity_w37_e_recover_push(EntityW37ECtrl *ctrl, EntityW37EActor *actor);

#endif
