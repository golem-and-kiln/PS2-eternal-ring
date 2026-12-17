/* Element icon drawing, CD stream request, interpolation, and particle helpers. */
#ifndef ER_ITEM_ITEM_ACT_G_H
#define ER_ITEM_ITEM_ACT_G_H

#include "common.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    s32 state;     /* 0x00 */
    s32 entry_id;  /* 0x04 */
    void *dst_buf; /* 0x08 */
} ItemActGCdReq;

typedef struct {
    u8 pad_00[0x24];    /* 0x00 */
    s32 active_entry;   /* 0x24 */
    s32 sector_count;   /* 0x28 */
    s32 last_completed; /* 0x2C */
} ItemActGCdArchive;

typedef struct {
    s32 start_x;  /* 0x00 */
    s32 start_y;  /* 0x04 */
    s32 end_x;    /* 0x08 */
    s32 end_y;    /* 0x0C */
    s32 cur_x;    /* 0x10 */
    s32 cur_y;    /* 0x14 */
    s32 step;     /* 0x18 */
    s32 duration; /* 0x1C */
} ItemActGInterp;

typedef struct {
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
    f32 z; /* 0x08 */
    f32 w; /* 0x0C */
} ItemActGVec4;

typedef struct ItemActGParticle {
    ItemActGVec4 pos;  /* 0x00 */
    s32 extra_0;       /* 0x10 */
    s32 extra_1;       /* 0x14 */
    s32 extra_2;       /* 0x18 */
    s32 extra_3;       /* 0x1C */
    s32 active_id;     /* 0x20 */
    s32 type;          /* 0x24 */
    s32 timer;         /* 0x28 */
    u8 pad_2C[0x24];   /* 0x2C */
    f32 vel[3];        /* 0x50 */
    u8 pad_5C[0x34];   /* 0x5C */
} ItemActGParticle;

typedef void (*ItemActGParticleInitFn)(ItemActGParticle *particle);

extern ItemActGCdArchive cd_archive_state;
extern ItemActGParticleInitFn item_particle_init_funcs[];
extern const s8 str_particle_over_error[];
extern ItemActGParticle *item_particle_pool;
extern ItemActGCdReq item_cd_req;

extern void gfx_set_gs_alpha(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void sound_ops_a_play_se_simple(s32 param0, s32 param1);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern void save_cd_read_entry(s32 entry_index, s8 *dst_buf, s32 sector_count, s32 sync_wait);
void item_act_g_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 depth_z, s32 shade, s32 alpha);
void item_act_g_play_cancel_sfx(s32 sfx_id);
void item_act_g_reset_cd_req(void);
void item_act_g_request_cd_read(s32 entry_id, void *dst_buf);
s32 item_act_g_poll_cd_read(void);
void item_act_g_noop_a(void);
void item_act_g_noop_b(void);
void item_act_g_interp_point(ItemActGInterp *interp);
void item_act_g_spawn_particles(s32 count, s32 type, ItemActGVec4 *pos, s32 extra_0, s32 extra_1, s32 extra_2, s32 extra_3);
void item_act_g_init_particle_vel(ItemActGParticle *particle);
void item_act_g_init_particle_scatter(ItemActGParticle *particle);
void item_act_g_init_particle_drift(ItemActGParticle *particle);

#endif
