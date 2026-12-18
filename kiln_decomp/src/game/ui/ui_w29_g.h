/* Actor model flag sync and actor range dispatch helpers. */
#ifndef ER_UI_UI_W29_G_H
#define ER_UI_UI_W29_G_H

#include "common.h"

typedef struct {
    u16 pad_00;      /* 0x000 */
    u16 flags;       /* 0x002 */
    u8 pad_04[0x17C]; /* 0x004 */
} UiW29GModelSlot;

typedef struct {
    u8 pad_00[0x38];     /* 0x00 */
    u16 default_flags2;  /* 0x38 */
} UiW29GActorConfig;

typedef struct {
    u8 pad_00[0x02];           /* 0x000 */
    u16 flags;                 /* 0x002 */
    u8 pad_04[0xE6];           /* 0x004 */
    u16 flags2;                /* 0x0EA */
    u8 pad_EC[0x10];           /* 0x0EC */
    UiW29GActorConfig *config; /* 0x0FC */
    u8 pad_100[0x50];          /* 0x100 */
    u16 state_counter;         /* 0x150 */
    u8 pad_152[0x06];          /* 0x152 */
    u16 model_index;           /* 0x158 */
} UiW29GActor;

typedef struct UiW29GActorSlot {
    UiW29GActor *actor;                                 /* 0x000 */
    u8 pad_04[0x56];                                    /* 0x004 */
    u8 flags;                                           /* 0x05A */
    u8 pad_5B[0x81];                                    /* 0x05B */
    void (*on_in_range)(struct UiW29GActorSlot *slot);  /* 0x0DC */
    void (*on_out_of_range)(struct UiW29GActorSlot *slot); /* 0x0E0 */
    u8 pad_E4[0x9C];                                    /* 0x0E4 */
} UiW29GActorSlot;

extern s32 stage_model_slots;

extern void entity_act_e_dispatch_actor_action(UiW29GActorSlot *slot);
extern s32 actor_update_range_flag(UiW29GActorSlot *slot);

s32 ui_w29_g_sync_actor_model_flag(UiW29GActorSlot *slot);
void ui_w29_g_reset_actor_and_update_range(UiW29GActorSlot *slot, UiW29GActor *actor);

#endif
