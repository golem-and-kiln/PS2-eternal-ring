/* Model instance transform matrices, point lighting structs, and Euler/VU0 builders. */
#ifndef ER_GFX_MODEL_MATRIX_H
#define ER_GFX_MODEL_MATRIX_H

#include "common.h"
#include <libvu0.h>

#define MODEL_PI 3.1415927f
#define MODEL_TWO_PI 6.2831855f
#define WRAP_ANGLE(angle) \
    (((angle) + MODEL_PI) - (f32)(s32)(((angle) + MODEL_PI) / MODEL_TWO_PI) * MODEL_TWO_PI - MODEL_PI)

typedef struct {
    sceVu0FVECTOR pos;   /* 0x00 (pos[3] = light radius) */
    sceVu0FVECTOR color; /* 0x10 */
} ModelPointLight;

typedef struct {
    u64 tbp0 : 14;
    u64 tbw : 6;
    u64 psm : 6;
    u64 tw : 4;
    u64 th : 4;
    u64 tcc : 1;
    u64 tfx : 2;
    u64 cbp : 14;
    u64 cpsm : 4;
    u64 csm : 1;
    u64 csa : 5;
    u64 cld : 3;
} GsTex0Bits;

typedef struct {
    u16 tri_count;     /* 0x00 */
    u16 pad02[3];      /* 0x02 */
    GsTex0Bits tex0;   /* 0x08 */
    u8 pad10[0x10];    /* 0x10 */
} ModelStripHeader;    /* 0x20 */

typedef struct {
    Uint128 pos;              /* 0x00 */
    Uint128 rot;              /* 0x10 */
    Uint128 scale;            /* 0x20 */
    u16 strip_count;          /* 0x30 */
    u16 pad32;                /* 0x32 */
    ModelStripHeader *strips; /* 0x34 */
    u16 vert_count;           /* 0x38 */
    u16 pad3A;                /* 0x3A */
    void *verts;              /* 0x3C */
    u16 norm_count;           /* 0x40 */
    u16 pad42;                /* 0x42 */
    void *norms;              /* 0x44 */
    u32 pad48[2];             /* 0x48 */
} ModelPartDef;               /* 0x50 */

typedef struct {
    u32 offset;   /* 0x00 */
    u32 pad04[3]; /* 0x04 */
} ModelOmdSlot;   /* 0x10 */

typedef struct {
    u32 pad00;      /* 0x00 */
    u16 part_index; /* 0x04 */
    u16 pad06;      /* 0x06 */
    u8 pad08[0x38]; /* 0x08 */
} ModelAnimEntry;   /* 0x40 */

typedef struct {
    u8 pad00[0x80];            /* 0x000 */
    ModelAnimEntry *tracks[32]; /* 0x080 */
    u8 pad100;                 /* 0x100 */
    u8 active_slot;            /* 0x101 */
    u8 pad102[2];              /* 0x102 */
} ModelAnimState;

typedef struct {
    u32 group_count; /* 0x00 */
    u8 *groups_ptr;  /* 0x04 */
    u8 *tail_ptr;    /* 0x08 */
    u32 tail_count;  /* 0x0C */
    u32 pad10[4];    /* 0x10 */
} ModelHmdHeader;    /* 0x20 */

typedef struct {
    sceVu0FMATRIX mat;   /* 0x00 */
    sceVu0FVECTOR pos;   /* 0x40 */
    sceVu0FVECTOR rot;   /* 0x50 */
    sceVu0FVECTOR scale; /* 0x60 */
    u8 pad70[0x08];      /* 0x70 */
    u8 hidden;           /* 0x78 */
    u8 pad79[0x27];      /* 0x79 */
} ModelPartNode;         /* 0xA0 */

typedef struct ModelInstance {
    u16 flags0;                   /* 0x000 */
    u16 flags;                    /* 0x002 */
    u16 part_count;               /* 0x004 */
    u16 mesh_count;               /* 0x006 */
    ModelPartDef *part_defs;      /* 0x008 */
    u32 pad0C;                    /* 0x00C */
    sceVu0FMATRIX view_mat;       /* 0x010 */
    sceVu0FMATRIX world_mat;      /* 0x050 */
    sceVu0FVECTOR pos;            /* 0x090 */
    sceVu0FVECTOR rot;            /* 0x0A0 */
    sceVu0FVECTOR scale;          /* 0x0B0 */
    u8 padC0[0x20];               /* 0x0C0 */
    ModelPartNode *part_nodes;    /* 0x0E0 */
    ModelAnimState *anim;         /* 0x0E4 */
    u16 render_flags;             /* 0x0E8 */
    u16 flags2;                   /* 0x0EA */
    u8 *omd_packet_end;           /* 0x0EC */
    ModelOmdSlot *omd_slots;      /* 0x0F0 */
    void *op2_extra;              /* 0x0F4 */
    ModelHmdHeader *hmd_data;     /* 0x0F8 */
    u32 padFC;                    /* 0x0FC */
    u32 vmd_count;                /* 0x100 */
    void *vmd_data;               /* 0x104 */
    u8 pad108[0x2C];              /* 0x108 */
    u8 *alt_packet_end;           /* 0x134 */
    struct ModelInstance *linked_model; /* 0x138 */
    ModelOmdSlot *sub_omd_slots;  /* 0x13C */
    ModelPointLight *point_light; /* 0x140 */
    u8 pad144[0x0E];              /* 0x144 */
    s16 flash_timer;              /* 0x152 */
    u8 *sub_packet_end;           /* 0x154 */
    u8 pad158[0x03];              /* 0x158 */
    u8 tex_bank_shifted;          /* 0x15B */
} ModelInstance;

void ModelXform_BuildPartMatrix(void *unused, ModelPartNode *part, sceVu0FMATRIX out_mat);
void ModelXform_BuildInstanceMatrix(ModelInstance *inst);
void ModelXform_BuildPlanarMatrix(ModelInstance *inst);
void ModelXform_BuildShadowViewMatrix(ModelInstance *inst);
void ModelXform_BuildXyzViewMatrix(ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot,
                                   sceVu0FVECTOR scale);
void ModelXform_BuildZyxViewMatrix(ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot,
                                   sceVu0FVECTOR scale);
void ModelXform_BuildWorldMatrixScaled(ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot,
                                       sceVu0FVECTOR scale);
void ModelXform_BuildBillboardViewMatrix(ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot,
                                         sceVu0FVECTOR scale);
void ModelXform_BuildSkyBillboardMatrix(ModelInstance *inst, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
void Matrix_BuildEulerZyx(sceVu0FMATRIX out_mat, sceVu0FVECTOR rot);
void Matrix_Multiply3x3(sceVu0FMATRIX dst, sceVu0FMATRIX lhs, sceVu0FMATRIX rhs);

extern sceVu0FMATRIX identity_matrix;
extern sceVu0FMATRIX model_unit_scale_matrix;
extern sceVu0FMATRIX screen_view_matrix;
extern sceVu0FMATRIX hud_view_matrix;
extern sceVu0FMATRIX world_view_matrix;
extern f32 game_camera_rot[];

#endif
