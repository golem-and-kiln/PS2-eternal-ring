/* Nearest actor target search and debug fog/clear-color editor helpers. */
#ifndef ER_MATH_TARGET_FOG_DEBUG_H
#define ER_MATH_TARGET_FOG_DEBUG_H

#include "common.h"
#include "core/game.h"
#include <libgraph.h>

typedef struct {
    u8 pad_00[0x48];       /* 0x00 */
    f32 fog_near;          /* 0x48 */
    f32 fog_far;           /* 0x4C */
    s32 fog_red;           /* 0x50 */
    s32 fog_green;         /* 0x54 */
    s32 fog_blue;          /* 0x58 */
    u8 pad_5C[0x46];       /* 0x5C */
    u8 clip_distance_step; /* 0xA2 */
    u8 pad_A3;             /* 0xA3 */
} MathTargetFogEnv;

typedef struct {
    u16 slot_count;       /* 0x00 */
    u16 prop_count;       /* 0x02 */
    u16 active_slots;     /* 0x04 */
    u8 pad_06[0x7A];      /* 0x06 */
    MathTargetFogEnv fog; /* 0x80 */
} MathTargetStageControl;

extern MathTargetStageControl *stage_control;
extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
extern s8 debug_fog_cursor_grid[4][4];

ActiveActorSlot *math_find_nearest_actor(f32 *origin_pos, f32 *out_distance, f32 max_distance);
void math_edit_debug_fog_and_clear(void);

#endif
