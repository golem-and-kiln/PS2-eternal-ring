/* Model asset loaders and binding helpers (TP2, OMD, OP2, VMD, HMD). */
#ifndef ER_GFX_MODEL_LOAD_H
#define ER_GFX_MODEL_LOAD_H

#include "gfx/model_matrix.h"

typedef struct {
    u16 part_count; /* 0x00 */
    u16 pad02;      /* 0x02 */
    u32 total_size; /* 0x04 */
    u8 pad08[8];    /* 0x08 */
} ModelOmdHeader;   /* 0x10 */

extern const char model_load_filename_fmt[];
extern const char str_cannot_read_omd_file[];

extern u8 *gfx_bind_tp2_model(u8 *data, ModelInstance *model, s32 skip_alloc);
extern u8 *gfx_bind_omd_model(u8 *data, ModelInstance *model, s32 skip_alloc);
extern u8 *gfx_bind_op2_model(u8 *data, ModelInstance *model);
extern u8 *gfx_bind_hmd_model(u8 *data, ModelInstance *model);

u8 *Model_LoadTp2File(char *filename, u8 *buf, ModelInstance *model, s32 skip_alloc);
u8 *Model_AllocPartNodes(u8 *arena_ptr, ModelInstance *model);
void Model_ResetTransform(ModelInstance *model);
u8 *Model_LoadOmdFile(char *filename, u8 *buf, ModelInstance *model, s32 skip_alloc);
u8 *Model_BindSubOmd(u8 *data, ModelInstance *model);
u8 *Model_LoadOmdHeaderOnlyFile(char *filename, u8 *buf, ModelInstance *model, s32 unused);
u8 *Model_BindOmdHeaderOnly(u8 *data, ModelInstance *model, s32 unused);
u8 *Model_LoadOp2File(char *filename, u8 *buf, ModelInstance *model);
u8 *Model_LoadVmdFile(char *filename, u8 *buf, ModelInstance *model);
u8 *Model_ParseVmd(u8 *data, ModelInstance *model);
u8 *Model_LoadHmdFile(char *filename, u8 *buf, ModelInstance *model);

#endif
