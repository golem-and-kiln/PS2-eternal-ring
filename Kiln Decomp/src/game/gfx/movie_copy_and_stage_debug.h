/* Split-ring movie buffer copy and stage debug render/light-matrix editors. */
#ifndef ER_GFX_MOVIE_COPY_AND_STAGE_DEBUG_H
#define ER_GFX_MOVIE_COPY_AND_STAGE_DEBUG_H

#include "common.h"
#include "gfx/movie.h"
#include <libvu0.h>

typedef struct {
    u8 pad_00[0x34];        /* 0x00 */
    u16 render_layer_flags; /* 0x34 */
    u8 pad_36[0x4A];        /* 0x36 */
} StageDebugModelInfo;      /* 0x80 */

typedef struct {
    u16 model_id;                    /* 0x000 */
    u16 flags;                       /* 0x002 */
    u16 part_count;                  /* 0x004 */
    u16 mesh_count;                  /* 0x006 */
    u8 pad_008[0xE0];                /* 0x008 */
    u16 render_flags;                /* 0x0E8 */
    u16 flags2;                      /* 0x0EA */
    u8 pad_0EC[0x10];                /* 0x0EC */
    StageDebugModelInfo *model_info; /* 0x0FC */
    u8 pad_100[0x80];                /* 0x100 */
} StageDebugModelSlot;               /* 0x180 */

typedef struct {
    u16 slot_count;   /* 0x00 */
    u16 prop_count;   /* 0x02 */
    u16 active_slots; /* 0x04 */
    u8 pad_06[0xDA];  /* 0x06 */
    u8 cull_enabled;  /* 0xE0 */
} StageDebugControl;

typedef struct {
    u8 pad_000[0x219];    /* 0x000 */
    s8 render_layer_flag; /* 0x219 */
} StageDebugGameWork;

extern sceVu0FMATRIX model_light_dir_matrix;
extern s32 gfx_stage_debug_delay_count;
extern s8 debug_fog_cursor_grid[4][4];
extern s32 gfx_debug_fog_editor_active;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;
extern StageDebugControl *stage_control;
extern StageDebugGameWork game_work_state;

extern s32 gfx_cull_stage_model_frustum(void *slot);
extern void math_edit_debug_fog_and_clear(void);

void gfx_dispatch_stage_debug_mode(s32 mode);
void gfx_edit_debug_light_matrix(void);

#endif
