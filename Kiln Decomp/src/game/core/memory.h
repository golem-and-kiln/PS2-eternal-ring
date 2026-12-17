/* Core memory arena layout and word-level clear/copy helpers. */
#ifndef ER_CORE_MEMORY_H
#define ER_CORE_MEMORY_H

#include "common.h"

#define MEMORY_POOL_CLEAR_WORDS         0x540000
#define MEMORY_ARENA_SUB_OFFSET         0x30000
#define MEMORY_ARENA_MAIN_OFFSET        0x200000
#define MEMORY_ARENA_PRIMARY_SIZE       0x1000000
#define MEMORY_ARENA_MID_SIZE           0x80000
#define MEMORY_ARENA_TAIL_SIZE          0x280000
#define MEMORY_WORK_BUF_PRIMARY_WORDS   0x4800
#define MEMORY_WORK_BUF_SECONDARY_WORDS 0x6000

typedef struct {
    u32 pad_00;         /* 0x00 */
    u8 *primary_base;   /* 0x04 */
    u8 *tail_base;      /* 0x08 */
    u8 *primary_cursor; /* 0x0C */
    u8 *tail_cursor;    /* 0x10 */
    u32 pad_14[3];      /* 0x14 */
    u8 *mid_base;       /* 0x20 */
} MemoryArena;

extern MemoryArena memory_arena_work;
extern MemoryArena *memory_arena;

extern u32 memory_arena_primary_size;
extern u32 memory_arena_mid_size;
extern u32 memory_arena_tail_size;
extern u32 memory_arena_main_offset;
extern u32 memory_arena_sub_offset;

extern u8 *memory_stage_pool_base;
extern u8 *memory_sub_pool_ptr;
extern u8 *memory_pool_cursor_base;
extern u8 *memory_main_pool_addr;
extern u8 *stage_asset_buf_a;
extern u8 *stage_asset_buf_b;
extern u8 *stage_asset_buf_c;

extern u8 memory_pool_storage[];
extern u8 stage_asset_primary_buf[];
extern u8 stage_asset_buf_c_storage[];
extern u32 memory_work_buf_primary[];

void Memory_InitArenas(void);
void Memory_ZeroWords(void *dst, s32 word_count);
void Memory_CopyWords(void *dst, const void *src, s32 word_count);
void Memory_ResetArenas(void);
void Memory_ConfigureArenas(s32 reset_defaults);

#endif
