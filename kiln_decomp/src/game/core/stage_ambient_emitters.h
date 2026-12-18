/* Stage ambient particle emitter initialization and model primitive flag setup. */
#ifndef ER_CORE_STAGE_AMBIENT_EMITTERS_H
#define ER_CORE_STAGE_AMBIENT_EMITTERS_H

#include "common.h"

#define STAGE_AMBIENT_MODEL_FLAG_ACTIVE 0x0001U
#define STAGE_AMBIENT_MODEL_FLAG2_LIT 0x0004U
#define STAGE_AMBIENT_PACKET_PRIM_BITS 0x2C0000
#define STAGE_AMBIENT_PARTICLE_CTRL 0x03000000U

typedef struct {
    f32 vec[4];
} __attribute__((aligned(16))) StageAmbientVec4;

typedef struct {
    u16 model_id;        /* 0x000 */
    u16 flags;           /* 0x002 */
    u8 pad_04[0xE6];     /* 0x004 */
    u16 flags2;          /* 0x0EA */
    u8 *omd_packet_end;  /* 0x0EC */
    u8 pad_F0[0x90];     /* 0x0F0 */
} StageAmbientModelSlot; /* 0x180 */

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} StageAmbientParticleParams;

extern s32 stage_model_slots;
extern StageAmbientParticleParams effect_particle_params;
extern const StageAmbientVec4 stage_particle_unit_scale_vec;
extern const StageAmbientVec4 stage_particle_neutral_color_vec;

extern void core_w29_a_set_packet_prim_bits(void *model, u8 *packet_data, s32 prim_bits);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);

void core_stage_ambient_emitters_init(void);

#endif
