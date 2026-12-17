/* Model animation completion check, part angle calculation, and active slot callbacks. */
#ifndef ER_GFX_TEX_OPS_C_H
#define ER_GFX_TEX_OPS_C_H

#include "common.h"
#include <math.h>
#include <string.h>

typedef struct {
    u8 pad_00[0x0C]; /* 0x00 */
    u32 duration;    /* 0x0C */
} TexOpsCAnimHeader;

typedef struct {
    TexOpsCAnimHeader *headers[32]; /* 0x000 */
    u8 pad_80[0x81];                /* 0x080 */
    u8 active_slot;                 /* 0x101 */
    u16 frame_timer;                /* 0x102 */
} TexOpsCAnimState;

typedef struct {
    u8 pad_00[0xA0]; /* 0x00 */
} TexOpsCPartNode;   /* 0xA0 */

typedef struct {
    u8 pad_00[0xE0];             /* 0x00 */
    TexOpsCPartNode *part_nodes; /* 0xE0 */
    TexOpsCAnimState *anim;      /* 0xE4 */
} TexOpsCModelInstance;

typedef struct {
    u8 pad_00[0x02]; /* 0x000 */
    u16 flags;       /* 0x002 */
    u8 pad_04[0xD8]; /* 0x004 */
    f32 callback_id; /* 0x0DC */
    u8 pad_E0[0x0A]; /* 0x0E0 */
    u16 flags2;      /* 0x0EA */
    u8 pad_EC[0x94]; /* 0x0EC */
} TexOpsCModelSlot;  /* 0x180 */

typedef struct {
    u16 slot_count;   /* 0x00 */
    u16 prop_count;   /* 0x02 */
    u16 active_slots; /* 0x04 */
} TexOpsCStageControl;

typedef void (*TexOpsCCallback)(TexOpsCModelSlot *slot);

extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;
extern TexOpsCStageControl *stage_control;
extern TexOpsCCallback model_slot_callbacks[];

extern void Vu0_ApplyMatrixNoTranslate(f32 *dst, void *matrix, f32 *vec);
extern f32 atan2f(f32 y, f32 x);
extern s32 gfx_find_anim_part_index(s32 entity, s32 param);

s32 tex_ops_c_is_anim_finished(TexOpsCModelInstance *model);
void tex_ops_c_calc_part_angles(TexOpsCModelInstance *model, s32 part_id, f32 *out_angles);
void tex_ops_c_nop(void);
void tex_ops_c_run_active_callbacks(void);

#endif
