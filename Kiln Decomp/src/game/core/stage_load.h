/* Stage archive loading, VRAM texture scrolling, and stage entity slot initialization. */
#ifndef ER_CORE_STAGE_LOAD_H
#define ER_CORE_STAGE_LOAD_H

#include "common.h"
#include <libgraph.h>
#include <libvu0.h>

#define CORE_STAGE_LOAD_SPR_ADDR 0x70000000
#define CORE_STAGE_MAX_SLOTS 1024
#define CORE_STAGE_MAX_PROPS 1024
#define CORE_STAGE_MAX_ACTORS 256
#define CORE_STAGE_MAX_EXTRAS 1792
#define CORE_STAGE_RELOC_COUNT 8

typedef struct {
    sceVu0FVECTOR pos;   /* 0x00 */
    sceVu0FVECTOR rot;   /* 0x10 */
    sceVu0FVECTOR scale; /* 0x20 */
    s32 model_id;        /* 0x30 */
    u32 pad_34;          /* 0x34 */
    u32 flags;           /* 0x38 */
    u32 pad_3C;          /* 0x3C */
    f32 radius_scale;    /* 0x40 */
    f32 height_scale;    /* 0x44 */
    s32 enemy_def_id;    /* 0x48 */
    f32 extra_param;     /* 0x4C */
    sceVu0FVECTOR base_pos; /* 0x50 */
    u8 pad_60[0x0F];     /* 0x60 */
    u8 entry_index;      /* 0x6F */
    u8 pad_70[0x10];     /* 0x70 */
} CoreStageLoadPlacement; /* 0x80 */

typedef struct {
    sceVu0FMATRIX mat; /* 0x00 */
    u8 pad_40[0x60];   /* 0x40 */
} CoreStageLoadPartNode; /* 0xA0 */

typedef struct {
    u8 pad_00[0x1E8];         /* 0x000 */
    f32 min_scale_threshold;  /* 0x1E8 */
    u8 pad_1EC[0x14];         /* 0x1EC */
} CoreStageLoadEnemyDef;      /* 0x200 */

typedef struct CoreStageLoadModelSlot {
    u16 model_id;                                /* 0x000 */
    u16 flags;                                   /* 0x002 */
    u16 part_count;                              /* 0x004 */
    u16 mesh_count;                              /* 0x006 */
    u8 pad_008[0x48];                            /* 0x008 */
    sceVu0FMATRIX world_mat;                     /* 0x050 */
    sceVu0FVECTOR pos;                           /* 0x090 */
    sceVu0FVECTOR rot;                           /* 0x0A0 */
    sceVu0FVECTOR scale;                         /* 0x0B0 */
    u8 pad_0C0[0x20];                            /* 0x0C0 */
    CoreStageLoadPartNode *part_nodes;           /* 0x0E0 */
    void *anim;                                  /* 0x0E4 */
    u16 render_flags;                            /* 0x0E8 */
    u16 flags2;                                  /* 0x0EA */
    u8 *omd_packet_end;                          /* 0x0EC */
    void *omd_slots;                             /* 0x0F0 */
    void *op2_extra;                             /* 0x0F4 */
    void *hmd_data;                              /* 0x0F8 */
    CoreStageLoadPlacement *model_info;          /* 0x0FC */
    u8 pad_100[0x14];                            /* 0x100 */
    f32 radius;                                  /* 0x114 */
    f32 height;                                  /* 0x118 */
    CoreStageLoadEnemyDef *enemy_def;            /* 0x11C */
    sceVu0FVECTOR home_pos;                      /* 0x120 */
    f32 placement_param;                         /* 0x130 */
    u8 *collision_data;                          /* 0x134 */
    struct CoreStageLoadModelSlot *linked_model; /* 0x138 */
    u8 pad_13C[0x44];                            /* 0x13C */
} CoreStageLoadModelSlot;                        /* 0x180 */

typedef struct {
    u16 slot_count;                                          /* 0x00000 */
    u16 prop_count;                                          /* 0x00002 */
    u16 active_slots;                                        /* 0x00004 */
    u16 extra_count;                                         /* 0x00006 */
    u8 pad_008[0xD9];                                        /* 0x00008 */
    u8 prim_mode;                                            /* 0x000E1 */
    u8 has_vram_pair_chunk;                                  /* 0x000E2 */
    u8 pad_0E3[0x3E];                                        /* 0x000E3 */
    u8 has_overlay_model;                                    /* 0x00121 */
    u8 pad_122[0x04];                                        /* 0x00122 */
    s8 has_linked_models;                                    /* 0x00126 */
    u8 pad_127;                                              /* 0x00127 */
    u32 reloc_offsets[CORE_STAGE_RELOC_COUNT];               /* 0x00128 */
    u8 pad_148[0x138];                                       /* 0x00148 */
    CoreStageLoadPlacement stage_placements[CORE_STAGE_MAX_SLOTS];   /* 0x00280 */
    CoreStageLoadPlacement prop_placements[CORE_STAGE_MAX_PROPS];    /* 0x20280 */
    CoreStageLoadPlacement actor_placements[CORE_STAGE_MAX_ACTORS];  /* 0x40280 */
    CoreStageLoadPlacement extra_placements[CORE_STAGE_MAX_EXTRAS];  /* 0x48280 */
} CoreStageLoadControl;                                      /* 0x80280 */

typedef struct {
    s32 map_data_offset;  /* 0x00 */
    s32 tex_table_offset; /* 0x04 */
    u32 pad_08[2];        /* 0x08 */
} CoreStageLoadPackageHeader; /* 0x10 */

typedef struct {
    u32 pad_00[2];  /* 0x00 */
    s32 format_tag; /* 0x08 */
} CoreStageLoadModelBlobHeader;

typedef struct {
    CoreStageLoadControl *stage_ctrl;             /* 0x00 */
    u8 *primary_base;                             /* 0x04 */
    u8 *tail_base;                                /* 0x08 */
    u8 *primary_cursor;                           /* 0x0C */
    u8 *tail_cursor;                              /* 0x10 */
    u8 *script_base;                              /* 0x14 */
    u8 *tex_table_ptr;                            /* 0x18 */
    u8 *tex_end_ptr;                              /* 0x1C */
    u8 *vram_buf_a;                               /* 0x20 */
    u8 *vram_buf_b;                               /* 0x24 */
    u8 *pad_28;                                   /* 0x28 */
    u8 *stage_5a_end;                             /* 0x2C */
    CoreStageLoadModelSlot *stage_models;         /* 0x30 */
    CoreStageLoadModelSlot *prop_models;          /* 0x34 */
    CoreStageLoadModelSlot *actor_models;         /* 0x38 */
    CoreStageLoadModelSlot *extra_models;         /* 0x3C */
    CoreStageLoadModelSlot *linked_stage_models;  /* 0x40 */
    u8 *pad_44;                                   /* 0x44 */
    CoreStageLoadModelSlot *linked_actor_models;  /* 0x48 */
} CoreStageLoadMemoryArena;

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
    u8 pad_20[0x10];   /* 0x20 */
    u8 active;         /* 0x30 */
    u8 pad_31[0x1F];   /* 0x31 */
} CoreStageLoadPlacementEntry; /* 0x50 */

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} CoreStageLoadCamera;

typedef struct {
    sceVu0FVECTOR vec0; /* 0x00 */
    sceVu0FVECTOR vec1; /* 0x10 */
    s32 active_flag;    /* 0x20 */
    u8 mode_flag;       /* 0x24 */
    u8 pad_25[0x1B];    /* 0x25 */
} CoreStageLoadCameraAnchor;

typedef struct {
    u8 pad_00[0xE0];       /* 0x000 */
    f32 height;            /* 0x0E0 */
    f32 eye_height_offset; /* 0x0E4 */
    f32 eye_drop_offset;   /* 0x0E8 */
    f32 target_floor_y;    /* 0x0EC */
} CoreStageLoadRenderWork;

extern CoreStageLoadMemoryArena *memory_arena;
extern CoreStageLoadControl *stage_control;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;
extern s32 script_extra_model_slots;
extern CoreStageLoadModelSlot *stage_linked_model_slots;
extern CoreStageLoadModelSlot *stage_actor_linked_slots;
extern CoreStageLoadEnemyDef *enemy_def_table;
extern CoreStageLoadModelSlot stage_env_overlay_model;
extern CoreStageLoadCamera game_camera;
extern CoreStageLoadCameraAnchor save_camera_anchor;
extern CoreStageLoadRenderWork player_render_work;
extern CoreStageLoadPlacementEntry stage_prop_placements[];
extern CoreStageLoadPlacementEntry stage_actor_placements[];

extern void FlushCache(s32 mode);
extern void core_gs_vram_copy_forward(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y,
                                      s32 width, s32 height, s32 dbp, s32 dbw, s32 dpsm,
                                      s32 dst_x, s32 dst_y);
extern void CdArchive_WaitAll(void);
extern s32 save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);
extern void GsState_SetFogColor(s32 red, s32 green, s32 blue);
extern s32 core_wait_cd_archive_loading(void);
extern u8 *core_alloc_stage_model_slots(u8 *arena_tail);
extern u8 *gfx_bind_omd_model(u8 *data, void *model, s32 skip_alloc);
extern void core_w29_a_set_packet_prim_bits(void *model, u8 *packet_data, s32 prim_bits);
extern u8 *gfx_clone_omd_packet(u8 *map_cursor, void *model);
extern u8 *gfx_bind_hmd_model(u8 *data, void *model);
extern u8 *gfx_bind_tp2_model(u8 *data, void *model, s32 skip_alloc);
extern void core_bind_model_placement(void *model, void *placement);
extern void ModelXform_BuildPartMatrix(void *unused, void *part, void *out_mat);
extern void Matrix_Multiply(void *dst, void *matrix, void *src);
extern void ModelXform_BuildWorldMatrixScaled(void *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
extern u8 *gfx_bind_op2_model(u8 *data, void *model);
extern u8 *gfx_bind_omd_model_shared_parts(u8 *data, void *model, s32 skip_alloc);
extern u8 *gfx_bind_anim_pack(u8 *data, void *model, s32 relocate);
extern void core_propagate_part_matrix(void *part_node);
extern void Vector_Copy(void *dst, void *src);
extern u8 *Texture_UploadTable(u8 *base, s32 upload);
extern void tex_ops_a_store_vram_pair(s32 use_alt);
extern char *Texture_UploadChunk(char *chunk, s32 upload);
extern u8 *core_init_stage_lighting_env(u8 *arena_tail);
extern void libdev_init_script_vm(u32 *script_base);

void core_gs_vram_shift_up(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y);
u8 *core_load_stage_package(s32 stage_id, u8 *arena_base);
void core_init_stage_entities(s32 stage_id);

#endif
