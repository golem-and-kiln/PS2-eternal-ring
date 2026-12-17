/* Memory pool clearing and initial arena partition setup (0x00101160 - 0x00101200). */
#include <stdint.h>
#include "common.h"
#include "core/core_w44_b.h"

void Memory_InitArenas(void) {
    u8 *pool;

    pool = memory_pool_storage;
    Memory_ZeroWords(pool, CORE_W44_B_MEMORY_POOL_CLEAR_WORDS);
    memory_arena_sub_offset = CORE_W44_B_MEMORY_ARENA_SUB_OFFSET;
    memory_arena_main_offset = CORE_W44_B_MEMORY_ARENA_MAIN_OFFSET;
    memory_arena_primary_size = CORE_W44_B_MEMORY_ARENA_PRIMARY_SIZE;
    memory_arena_mid_size = CORE_W44_B_MEMORY_ARENA_MID_SIZE;
    memory_arena_tail_size = CORE_W44_B_MEMORY_ARENA_TAIL_SIZE;

    Memory_ResetArenas();

    memory_main_pool_addr = (u32)(uintptr_t)(pool + memory_arena_main_offset);
    stage_asset_buf_a = stage_asset_primary_buf;
    stage_asset_buf_b = stage_asset_primary_buf;
    stage_asset_buf_c = stage_asset_buf_c_storage;

    Memory_ZeroWords(memory_work_buf_primary, CORE_W44_B_MEMORY_WORK_BUF_PRIMARY_WORDS);
    Memory_ZeroWords(active_actor_slots, CORE_W44_B_MEMORY_WORK_BUF_SECONDARY_WORDS);
}
