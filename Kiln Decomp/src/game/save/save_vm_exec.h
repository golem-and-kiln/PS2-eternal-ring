/* Script VM execution helpers: slot dispatch, expression evaluation, and part/fade opcodes. */
#ifndef ER_SAVE_SAVE_VM_EXEC_H
#define ER_SAVE_SAVE_VM_EXEC_H

#include "common.h"

typedef union {
    s32 as_s32;
    u32 as_u32;
    f32 as_f32;
} SaveVmExprValue;

typedef struct {
    u32 type;              /* 0x00 */
    SaveVmExprValue value; /* 0x04 */
} SaveVmExprPair;

typedef struct {
    s32 active;             /* 0x00 */
    SaveVmExprPair args[16]; /* 0x04 */
    s32 step;               /* 0x84 */
    s32 saved_a;            /* 0x88 */
    s32 saved_b;            /* 0x8C */
    s32 pad_90;             /* 0x90 */
    f32 saved_f32;          /* 0x94 */
    s32 extra_words[3];     /* 0x98 */
} SaveVmCmdSlot;

typedef struct {
    s16 active;             /* 0x000 */
    u8 pad_02[2];           /* 0x002 */
    u32 *code;              /* 0x004 */
    s32 target;             /* 0x008 */
    SaveVmCmdSlot slots[16]; /* 0x00C */
    u8 local_vars[0x200];   /* 0xA4C */
} SaveVmThreadCtx;

typedef void (*SaveVmSlotFn)(SaveVmCmdSlot *slot);

typedef struct {
    s32 state;          /* 0x000 */
    s32 count;          /* 0x004 */
    u16 sub_id;         /* 0x008 */
    u16 cmd_id;         /* 0x00A */
    u8 pad_0c[0x34];    /* 0x00C */
    u32 params[0x100];  /* 0x040 */
} SaveVmExternalDispatch;

typedef struct {
    u8 pad_00[0x21C];      /* 0x000 */
    u8 fade_color_active;  /* 0x21C */
    u8 fade_color_a;       /* 0x21D */
    u8 fade_color_b;       /* 0x21E */
} SaveVmFadeControl;

typedef struct {
    u8 pad_00[0x50]; /* 0x00 */
    f32 rot[4];      /* 0x50 */
    u8 pad_60[0x28]; /* 0x60 */
    u8 skip_anim;    /* 0x88 */
    u8 pad_89[0x17]; /* 0x89 */
} SaveVmEntityPart;

typedef struct {
    u8 pad_00[0xE0];         /* 0x00 */
    SaveVmEntityPart *parts; /* 0xE0 */
} SaveVmEntityModel;

extern u8 save_vm_operand_type_error;
extern SaveVmExternalDispatch script_external_state;
extern SaveVmSlotFn save_vm_slot_handlers_lo[];
extern SaveVmSlotFn save_vm_slot_handlers_mid[];
extern SaveVmSlotFn save_vm_slot_handlers_hi[];
extern SaveVmFadeControl game_work_state;

extern s32 gfx_find_anim_part_index(void *entity, s32 part_id);
extern void libdev_fill_words(void *dst, s32 word_count, s32 fill_value);
extern s32 libdev_alloc_vm_slot(void *script);
extern SaveVmEntityModel *script_get_target_entity(s32 kind, s32 index);
extern void save_w41_a_read_table_var(void *out, u32 packed, s32 offset);
extern void save_w41_a_read_local_var(void *out, void *script, u32 packed, s32 offset);
extern void save_w41_a_read_global_var(void *out, u32 packed, s32 offset);
extern void save_w41_a_write_table_var(void *src, u32 packed, s32 offset);
extern void save_w41_a_write_local_var(void *src, void *script, u32 packed, s32 offset);
extern void save_w41_a_write_global_var(void *src, u32 packed, s32 offset);

s32 save_vm_dispatch_slots(SaveVmThreadCtx *script);
s32 save_vm_eval_branch(SaveVmThreadCtx *script, u32 *code);
u32 *save_vm_eval_assign(SaveVmThreadCtx *script, u32 *code);
void save_vm_eval_operand(SaveVmThreadCtx *script, const u32 *expr, SaveVmExprPair *out);
u32 *save_vm_spawn_slot_cmd(SaveVmThreadCtx *script, u32 *code);
u32 *save_vm_dispatch_external(u32 *code);
void save_vm_op_oscillate_part(SaveVmCmdSlot *cmd);
void save_vm_op_fade_color_out(SaveVmCmdSlot *cmd);

#endif
