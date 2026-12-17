/* Stage resource initialization, memory arena setup, and menu overlay draw. */
#ifndef ER_CORE_CORE_W44_B_H
#define ER_CORE_CORE_W44_B_H

#include "common.h"
#include <libgraph.h>

#define CORE_W44_B_MEMORY_POOL_CLEAR_WORDS         0x540000
#define CORE_W44_B_MEMORY_ARENA_SUB_OFFSET         0x30000
#define CORE_W44_B_MEMORY_ARENA_MAIN_OFFSET        0x200000
#define CORE_W44_B_MEMORY_ARENA_PRIMARY_SIZE       0x1000000
#define CORE_W44_B_MEMORY_ARENA_MID_SIZE           0x80000
#define CORE_W44_B_MEMORY_ARENA_TAIL_SIZE          0x280000
#define CORE_W44_B_MEMORY_WORK_BUF_PRIMARY_WORDS   0x4800
#define CORE_W44_B_MEMORY_WORK_BUF_SECONDARY_WORDS 0x6000

typedef struct {
    u8 pad_00[0x172]; /* 0x000 */
    u8 stage_id;      /* 0x172 */
    u8 pad_173[0x4D]; /* 0x173 */
} CoreW44BRenderWork;

typedef struct {
    u8 entry_id;     /* 0x00 */
    u8 pad_01[0x06]; /* 0x01 */
    s8 load_flag;    /* 0x07 */
    u8 pad_08[0xF8]; /* 0x08 */
} CoreW44BSpellEntry;

typedef struct {
    s32 pos_x; /* 0x00 */
    s32 pos_y; /* 0x04 */
    s32 pos_z; /* 0x08 */
    s32 pad;   /* 0x0C */
} CoreW44BSpriteVertex;

extern CoreW44BRenderWork player_render_work;
extern u8 equipped_spell_slots[];
extern u8 stage_model_work[];
extern u32 memory_work_buf_primary[];
extern u8 active_actor_slots[];
extern u32 memory_arena_primary_size;
extern u32 memory_arena_mid_size;
extern u32 memory_arena_tail_size;
extern u32 memory_arena_main_offset;
extern u32 memory_arena_sub_offset;
extern u8 *memory_stage_pool_base;
extern u8 *tex_table_base_ptr;
extern u32 memory_main_pool_addr;
extern u8 *stage_asset_buf_a;
extern u8 *stage_asset_buf_b;
extern u8 *stage_asset_buf_c;
/* match: volatile prevents hoisting spell_entry_table load out of the slot loop */
extern u8 * volatile spell_entry_table;
extern u8 memory_pool_storage[];
extern u8 stage_asset_primary_buf[];
extern u8 stage_asset_buf_c_storage[];

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void Memory_ResetArenas(void);
extern void item_w29_c_load_stage_data(void *buf, s32 stage_id);
extern void item_w29_c_init_stage_model(void *model, u8 *buf, s32 stage_id);
extern u8 *Texture_UploadTable(u8 *base, s32 upload);
extern void save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);
extern void gfx_cache_texture_table_slot(void *buf, s32 slot_idx);
extern void core_draw_tex_sprite_ctx1(s32 *color, CoreW44BSpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);

void core_w44_b_init_stage_resources(void);
void Memory_InitArenas(void);
void core_w44_b_draw_menu_overlay(void);

#endif
