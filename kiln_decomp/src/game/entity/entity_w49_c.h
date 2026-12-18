/* Entity root-tree nearest peer lookup and controller array initialization. */
#ifndef ER_ENTITY_ENTITY_W49_C_H
#define ER_ENTITY_ENTITY_W49_C_H

#include "common.h"

typedef struct EntityW49CCtrl EntityW49CCtrl;
typedef struct EntityW49CActor EntityW49CActor;

typedef void (*EntityW49CStepFn)(EntityW49CCtrl *ctrl, EntityW49CActor *actor);

typedef struct {
    u8 pad_00[0x36]; /* 0x00 */
    u8 spawn_mode;   /* 0x36 */
    u8 pad_37[0x37]; /* 0x37 */
    u8 parent_index; /* 0x6E */
    u8 pad_6F;       /* 0x6F */
    u16 init_param;  /* 0x70 */
} EntityW49CActorParams;

typedef struct {
    u8 pad_00[0x0A]; /* 0x00 */
    u8 entity_id;    /* 0x0A */
} EntityW49CActorData;

struct EntityW49CActor {
    u16 pad_00;                    /* 0x000 */
    u16 flags;                     /* 0x002 */
    u8 pad_04[0xF8];               /* 0x004 */
    EntityW49CActorParams *params; /* 0x0FC */
    u8 pad_100[0x1C];              /* 0x100 */
    EntityW49CActorData *data;     /* 0x11C */
    u8 pad_120[0x60];              /* 0x120 */
};                                 /* 0x180 */

struct EntityW49CCtrl {
    EntityW49CActor *actor;  /* 0x000 */
    u16 entity_id;           /* 0x004 */
    u8 index;                /* 0x006 */
    u8 sub_index;            /* 0x007 */
    u8 pad_08[0x52];         /* 0x008 */
    u8 flags;                /* 0x05A */
    u8 pad_5B[0x09];         /* 0x05B */
    s16 health;              /* 0x064 */
    u8 pad_66[0x04];         /* 0x066 */
    u16 init_param;          /* 0x06A */
    u8 pad_6C[0x7C];         /* 0x06C */
    EntityW49CCtrl *parent;  /* 0x0E8 */
    EntityW49CCtrl *child;   /* 0x0EC */
    EntityW49CCtrl *sibling; /* 0x0F0 */
    u8 pad_F4[0x8C];         /* 0x0F4 */
};                           /* 0x180 */

extern u8 stage_entity_spawn_flags[][32];
extern EntityW49CStepFn entity_init_step_table[];
extern s32 current_stage_id;
extern s32 entity_init_reset_flag;

extern void entity_attach_child(EntityW49CCtrl *parent, EntityW49CCtrl *child);
extern void entity_init_controller(EntityW49CCtrl *ctrl, EntityW49CActor *actor, u16 entity_id);
extern EntityW49CCtrl *entity_find_nearest_peer_node(EntityW49CCtrl *ctrl, EntityW49CCtrl *node, f32 *best_dist);
extern EntityW49CCtrl *entity_act_d_find_first_child(EntityW49CCtrl *parent, EntityW49CCtrl *ctrls, s32 count);
extern s32 entity_w31_d_call_step_handler(EntityW49CCtrl *ctrl, EntityW49CStepFn handler);

EntityW49CCtrl *entity_w49_c_find_nearest_peer(EntityW49CCtrl *ctrl, f32 max_dist);
void entity_w49_c_init_controllers(s32 count, EntityW49CCtrl *ctrls, EntityW49CActor *actors);

#endif
