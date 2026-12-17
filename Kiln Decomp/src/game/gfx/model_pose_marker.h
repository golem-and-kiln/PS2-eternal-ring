/* Model pose animation blending, dynamic vertex/OMD packet cloning, and bone marker queries. */
#ifndef ER_GFX_MODEL_POSE_MARKER_H
#define ER_GFX_MODEL_POSE_MARKER_H

#include "common.h"

#define GFX_POSE_FLAG_ANIM_ACTIVE 0x0001
#define GFX_POSE_FLAG_OP2_REMAP   0x4000
#define GFX_POSE_FLAG_OMD_PACKET  0x8000
#define GFX_POSE_BONE_NONE        0xFFFF
#define GFX_POSE_OMD_QWC_MASK     0xEFFFFFFF

typedef struct {
    f32 vec[4];
} __attribute__((aligned(16))) GfxPoseVec4;

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    f32 pos[4];      /* 0x10 */
    u8 pad_20[0x20]; /* 0x20 */
    f32 rot[4];      /* 0x40 */
    u8 pad_50[0x30]; /* 0x50 */
} GfxPoseAnimKeyframe; /* 0x80 */

typedef struct {
    u8 pad_00[0x04];                /* 0x00 */
    u16 bone_id;                    /* 0x04 */
    u8 pad_06[0x2A];                /* 0x06 */
    GfxPoseAnimKeyframe *keyframes; /* 0x30 */
    u8 pad_34[0x0C];                /* 0x34 */
} GfxPoseAnimTrack;                 /* 0x40 */

typedef struct {
    u8 pad_00[0x80];              /* 0x000 */
    GfxPoseAnimTrack *tracks[32]; /* 0x080 */
    u8 pad_100;                   /* 0x100 */
    u8 active_slot;               /* 0x101 */
    u16 pad_102;                  /* 0x102 */
} GfxPoseAnimState;

typedef struct {
    f32 mat[4][4];          /* 0x00 */
    f32 pos[4];             /* 0x40 */
    f32 rot[4];             /* 0x50 */
    u8 pad_60[0x24];        /* 0x60 */
    GfxPoseVec4 *work_verts;/* 0x84 */
    u8 skip_anim;           /* 0x88 */
    u8 pad_89[0x17];        /* 0x89 */
} GfxPosePartNode;          /* 0xA0 */

typedef struct {
    u16 vert_count;  /* 0x00 */
    u8 pad_02[0x1E]; /* 0x02 */
} GfxPoseStripHeader; /* 0x20 */

typedef struct {
    u16 vert_index;  /* 0x00 */
    u8 pad_02[0x0E]; /* 0x02 */
    f32 color_r;     /* 0x10 */
    f32 color_g;     /* 0x14 */
    f32 color_b;     /* 0x18 */
    f32 color_a;     /* 0x1C */
} GfxPoseStripVertex; /* 0x20 */

typedef struct {
    u8 pad_00[0x30];    /* 0x00 */
    u16 strip_count;    /* 0x30 */
    u16 pad_32;         /* 0x32 */
    u8 *strips;         /* 0x34 */
    u16 vert_count;     /* 0x38 */
    u16 pad_3A;         /* 0x3A */
    GfxPoseVec4 *verts; /* 0x3C */
    u8 pad_40[0x10];    /* 0x40 */
} GfxPosePartDef;       /* 0x50 */

typedef struct {
    u8 pad_00[0x0A]; /* 0x00 */
    u16 strip_count; /* 0x0A */
    u32 pad_0C;      /* 0x0C */
} GfxPoseOmdSlot;    /* 0x10 */

typedef struct {
    s32 tag_word;    /* 0x00 */
    u8 pad_04[0x7C]; /* 0x04 */
} GfxPoseOmdStripHeader; /* 0x80 */

typedef struct {
    f32 pos[4];      /* 0x00 */
    u8 pad_10[0x20]; /* 0x10 */
    f32 color[4];    /* 0x30 */
} GfxPoseOmdVertex;  /* 0x40 */

typedef struct {
    u8 pad_00[0x04];            /* 0x000 */
    u16 part_count;             /* 0x004 */
    u16 mesh_count;             /* 0x006 */
    GfxPosePartDef *part_defs;  /* 0x008 */
    u8 pad_0C[0xD4];            /* 0x00C */
    GfxPosePartNode *part_nodes;/* 0x0E0 */
    GfxPoseAnimState *anim;     /* 0x0E4 */
    u16 render_flags;           /* 0x0E8 */
    u16 pad_EA;                 /* 0x0EA */
    u8 *omd_packet_end;         /* 0x0EC */
    GfxPoseOmdSlot *omd_slots;  /* 0x0F0 */
    u8 pad_F4[0x40];            /* 0x0F4 */
    u8 *alt_packet_end;         /* 0x134 */
} GfxPoseModelInstance;

extern void Memory_CopyWords(void *dst, const void *src, s32 word_count);
extern s32 gfx_find_anim_part_index(void *model, s32 bone_id);
extern void tex_ops_a_select_anim_slot(void *model, s32 slot);

s32 gfx_blend_pose_to_anim_slot(GfxPoseModelInstance *model, s32 slot, f32 blend_rate);
s32 gfx_blend_pose_to_anim_slot_clamped(GfxPoseModelInstance *model, s32 slot, f32 blend_rate,
                                        f32 min_rot_step, f32 max_rot_step);
u8 *gfx_copy_part_work_verts(u8 *dst_buf, GfxPoseModelInstance *model);
u8 *gfx_clone_omd_packet(u8 *dst_buf, GfxPoseModelInstance *model);
void gfx_wave_part_verts_y(GfxPoseModelInstance *model, s32 part_idx);
void gfx_find_bone_marker_pos(GfxPoseModelInstance *model, s32 bone_id, f32 *out_pos);
void gfx_find_nth_bone_marker_pos(GfxPoseModelInstance *model, s32 bone_id, f32 *out_pos, s32 skip_count);
s32 gfx_count_bone_markers(GfxPoseModelInstance *model, s32 bone_id);

#endif
