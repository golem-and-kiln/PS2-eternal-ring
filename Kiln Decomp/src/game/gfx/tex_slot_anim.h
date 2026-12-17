/* GS texture slot VRAM cache helpers and model keyframe animation clip binding/playback. */
#ifndef ER_GFX_TEX_SLOT_ANIM_H
#define ER_GFX_TEX_SLOT_ANIM_H

#include "common.h"
#include "gfx/model_matrix.h"

#define GFX_ANIM_FLAG_ACTIVE      0x0001
#define GFX_ANIM_FLAG_OP2_REMAP   0x4000
#define GFX_ANIM_BONE_NONE        0xFFFF

typedef struct {
    u16 frame;             /* 0x00 */
    u16 duration;          /* 0x02 */
    u8 pad04[0x0C];        /* 0x04 */
    Uint128 pos;           /* 0x10 */
    Uint128 pos_in;        /* 0x20 */
    Uint128 pos_out;       /* 0x30 */
    Uint128 rot;           /* 0x40 */
    Uint128 rot_in;        /* 0x50 */
    Uint128 rot_out;       /* 0x60 */
    Uint128 scale;         /* 0x70 */
} GfxAnimKeyframe;         /* 0x80 */

typedef union {
    u32 offset;
    GfxAnimKeyframe *frames;
} GfxAnimKeyframeRef;

typedef union {
    u32 offset;
    u8 *target;
} GfxAnimTrackLink;

typedef struct {
    u16 keyframe_count;           /* 0x00 */
    u16 pad02;                    /* 0x02 */
    u16 bone_id;                  /* 0x04 */
    u16 part_index;               /* 0x06 */
    u8 pad08[0x28];               /* 0x08 */
    GfxAnimKeyframeRef keyframes; /* 0x30 */
    u32 pad34;                    /* 0x34 */
    GfxAnimTrackLink parent;      /* 0x38 */
    GfxAnimTrackLink sibling;     /* 0x3C */
} GfxAnimTrackEntry;              /* 0x40 */

typedef struct {
    u32 pad00[2];    /* 0x00 */
    u16 track_count; /* 0x08 */
    u16 pad0A;       /* 0x0A */
    u32 frame_count; /* 0x0C */
} GfxAnimClipHeader; /* 0x10 */

typedef struct {
    u32 clip_count; /* 0x00 */
    u32 pad04[3];   /* 0x04 */
} GfxAnimPackHeader; /* 0x10 */

typedef struct {
    u32 offset;   /* 0x00 */
    u32 pad04[3]; /* 0x04 */
} GfxAnimPackEntry; /* 0x10 */

typedef struct {
    GfxAnimClipHeader *clips[32];   /* 0x000 */
    GfxAnimTrackEntry *tracks[32];  /* 0x080 */
    u8 slot_count;                  /* 0x100 */
    u8 active_slot;                 /* 0x101 */
    u16 frame_timer;                /* 0x102 */
    u8 pad104[0x0C];                /* 0x104 */
} GfxAnimState;                     /* 0x110 */

typedef struct GfxAnimPartNode {
    sceVu0FMATRIX mat;               /* 0x00 */
    Uint128 pos;                     /* 0x40 */
    Uint128 rot;                     /* 0x50 */
    Uint128 scale;                   /* 0x60 */
    struct GfxAnimPartNode *parent;  /* 0x70 */
    struct GfxAnimPartNode *sibling; /* 0x74 */
    u16 pad78;                       /* 0x78 */
    u16 part_index;                  /* 0x7A */
    s32 keyframe_index;              /* 0x7C */
    u8 pad80[8];                     /* 0x80 */
    u8 skip_anim;                    /* 0x88 */
    u8 pad89[0x17];                  /* 0x89 */
} GfxAnimPartNode;                   /* 0xA0 */

typedef struct {
    u32 pad00[2];  /* 0x00 */
    s32 target_id; /* 0x08 */
    s32 resolved;  /* 0x0C */
} GfxAnimOp2RemapEntry; /* 0x10 */

typedef struct {
    u8 pad00[0x04];                  /* 0x00 */
    u16 part_count;                  /* 0x04 */
    u16 mesh_count;                  /* 0x06 */
    u8 pad08[0xD8];                  /* 0x08 */
    GfxAnimPartNode *part_nodes;     /* 0xE0 */
    GfxAnimState *anim;              /* 0xE4 */
    u16 render_flags;                /* 0xE8 */
    u8 padEA[0x0A];                  /* 0xEA */
    GfxAnimOp2RemapEntry *op2_extra; /* 0xF4 */
} GfxAnimModelInstance;

extern GfxAnimPartNode gfx_static_anim_part_nodes[];
extern u8 gfx_tex_slot_pixel_cache[];
extern u8 gfx_tex_slot_clut_cache[];

extern void tex_ops_a_hermite_blend(void *dst, void *vector0, void *vector1, void *vector2, void *vector3, f32 blend_t);

void Texture_UploadTableAll(char *base);
void gfx_cache_texture_table_slot(void *base, s32 slot);
u8 *gfx_bind_anim_clip(u8 *data, GfxAnimModelInstance *model, s32 relocate);
u8 *gfx_alloc_and_bind_anim_clip(u8 *data, GfxAnimModelInstance *model, u8 **arena_cursor);
u8 *gfx_bind_anim_pack(u8 *data, GfxAnimModelInstance *model, s32 relocate);
u8 *gfx_bind_static_anim_clip(u8 *data, GfxAnimModelInstance *model);
void gfx_update_model_anim(GfxAnimModelInstance *model);

#endif
