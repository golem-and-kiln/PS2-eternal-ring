/* Shared core game work structs and global declarations for Eternal Ring. */
#ifndef ER_CORE_GAME_H
#define ER_CORE_GAME_H

#include "common.h"
#include "input/pad.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} SplitWord;

typedef struct {
    f32 camera_matrix[4][4]; /* 0x000 */
    u8 pad40[0x30];          /* 0x040 */
    f32 fog_scroll_delta[3]; /* 0x070 */
    u8 pad7C[0x12C];         /* 0x07C */
    s32 pad_mode;            /* 0x1A8 */
    u8 pad1AC[0x0C];         /* 0x1AC */
    s16 rumble_power;        /* 0x1B8 */
    s16 rumble_timer;        /* 0x1BA */
    s16 overlay_timer;       /* 0x1BC */
    u16 pad1BE;              /* 0x1BE */
} RenderWorkState;

typedef struct {
    u8 pad00[0x71];        /* 0x000 */
    s8 rumble_enabled;     /* 0x071 */
    u8 pad72;              /* 0x072 */
    s8 pressure_mode;      /* 0x073 */
    u8 pad74[2];           /* 0x074 */
    u8 prev_pressure_mode; /* 0x076 */
    u8 pad77[0x191];       /* 0x077 */
    u8 boot_flags[4];      /* 0x208 */
    u8 pad20C[7];          /* 0x20C */
    s8 clock_pause_a;      /* 0x213 */
    s8 clock_pause_b;      /* 0x214 */
    u8 pad215[0x57];       /* 0x215 */
    s8 pad_mode_locked;    /* 0x26C */
    u8 pad26D[0x1B];       /* 0x26D */
    u32 mode_flags;        /* 0x288 */
    u8 pad28C[0x274];      /* 0x28C */
} GameWorkState;

typedef struct {
    u32 pad00;       /* 0x000 */
    u16 part_count;  /* 0x004 */
    u16 pad06;       /* 0x006 */
    u32 pad08[0x54]; /* 0x008 */
    u8 pad158[3];    /* 0x158 */
    u8 tex_shifted;  /* 0x15B */
    u32 pad15C[9];   /* 0x15C */
} EntityModelSlot;

typedef struct {
    u16 pad00;       /* 0x00 */
    u16 flags;       /* 0x02 */
    u8 pad04[0x6C];  /* 0x04 */
    s16 *scores;     /* 0x70 */
    u8 pad74[0x1C];  /* 0x74 */
    f32 position[4]; /* 0x90 */
} ActorState;

typedef struct {
    ActorState *actor; /* 0x000 */
    u8 pad04[0x60];    /* 0x004 */
    s16 health;        /* 0x064 */
    u8 pad66[0x11A];   /* 0x066 */
} ActiveActorSlot;

extern PadReport pad_report;
extern u32 game_clock_state[];
extern RenderWorkState player_render_work;
extern GameWorkState game_work_state;
extern EntityModelSlot entity_model_slots[0x100];
extern ActiveActorSlot active_actor_slots[0x40];
extern u32 game_frame_counter;
extern SplitWord pad_buttons_held;

void Movie_UnusedStub(void);

extern char *tex_table_base_ptr;

#endif