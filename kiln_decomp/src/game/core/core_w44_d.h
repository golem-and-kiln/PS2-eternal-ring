/* Stage model slot transform synchronization helpers. */
#ifndef ER_CORE_CORE_W44_D_H
#define ER_CORE_CORE_W44_D_H

#include "common.h"
#include "math/vu0.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR pos;     /* 0x00 */
    sceVu0FVECTOR rot;     /* 0x10 */
    u8 pad_20[0x10];       /* 0x20 */
    u8 active;             /* 0x30 */
    u8 pad_31[0x1F];       /* 0x31 */
} CoreW44DPlacementEntry;  /* 0x50 */

typedef struct {
    u8 pad_00[0x6F]; /* 0x00 */
    u8 entry_index;  /* 0x6F */
} CoreW44DModelInfo;

typedef struct {
    u8 pad_00[0x90];               /* 0x000 */
    sceVu0FVECTOR pos;             /* 0x090 */
    sceVu0FVECTOR rot;             /* 0x0A0 */
    u8 pad_B0[0x4C];               /* 0x0B0 */
    CoreW44DModelInfo *model_info; /* 0x0FC */
    u8 pad_100[0x80];              /* 0x100 */
} CoreW44DModelSlot;               /* 0x180 */

typedef struct {
    u16 slot_count;   /* 0x00 */
    u16 prop_count;   /* 0x02 */
    u16 active_slots; /* 0x04 */
} CoreW44DStageControl;

extern CoreW44DPlacementEntry stage_prop_placements[];
extern CoreW44DPlacementEntry stage_actor_placements[];
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;
extern CoreW44DStageControl *stage_control;

void core_w44_d_sync_slot_transforms(void);

#endif
