#ifndef ER_ITEM_ITEM_W29_C_H
#define ER_ITEM_ITEM_W29_C_H

#include "common.h"
#include "sound/sound.h"

typedef struct {
    u8 pad_00[0xB0]; /* 0x00 */
    f32 scale[3];    /* 0xB0 */
    u8 pad_BC[0x30]; /* 0xBC */
    s32 tex_param;   /* 0xEC */
} ItemW29CModelInstance;

typedef struct {
    u8 pad_00[0xFC];  /* 0x000 */
    u8 *model_data;   /* 0x0FC */
    u8 pad_100[0x72]; /* 0x100 */
    s8 anim_slot;     /* 0x172 */
} ItemW29CRenderWork;

typedef struct {
    u8 pad_00[0x08];   /* 0x00 */
    s32 header_offset; /* 0x08 */
    s32 sample_offset; /* 0x0C */
    u8 pad_10[0x18];   /* 0x10 */
    s32 header_size;   /* 0x28 */
    s32 sample_size;   /* 0x2C */
} ItemW29CVoicePack;

typedef struct {
    u8 pad_00[0x30];  /* 0x00 */
    s32 voice_se;     /* 0x30 */
    u8 pad_34[0x2C];  /* 0x34 */
    s32 current_slot; /* 0x60 */
} ItemW29CBgmDriverState;

extern ItemW29CRenderWork player_render_work;
extern u32 memory_main_pool_addr;
extern u8 *player_weapon_hit_verts;
extern ItemW29CBgmDriverState *bgm_driver_state;

extern void FlushCache(s32 mode);
extern void save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);
extern u8 *gfx_bind_omd_model(u8 *data, void *model, s32 skip_alloc);
extern u8 *core_w28_a_bind_anim_pack_static(u8 *data, void *model);
extern u8 *Texture_UploadTable(u8 *base, s32 upload);
extern void core_w29_a_set_packet_prim_bits(void *model, s32 param, s32 size);
extern void tex_ops_a_select_anim_slot(s32 entity, s32 slot);
extern void Texture_SendTexFlush(void);

void item_w29_c_load_stage_data(void *dst_buf, s32 stage_id);
void item_w29_c_init_stage_model(ItemW29CModelInstance *model, u8 *model_buf, s32 anim_slot);
void item_w29_c_load_se_voice_bank(void);

#endif
