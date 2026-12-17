/* GS TEX2 setup, time-of-day world lighting/clock updates, and OMD packet vertex effects. */
#ifndef ER_CORE_WORLD_LIGHTING_AND_OMD_FX_H
#define ER_CORE_WORLD_LIGHTING_AND_OMD_FX_H

#include "common.h"
#include <libgraph.h>
#include <libvu0.h>

#define CORE_OMD_STRIP_QWC_MASK 0xEFFFFFFF
#define CORE_SKY_HOURS_PER_DAY  24
#define CORE_CLOCK_SECONDS_DAY  86400
#define CORE_CLOCK_NOON_OFFSET  43200

typedef struct {
    u8 pad_00[3];      /* 0x00 */
    u8 hour;           /* 0x03 */
    u8 minute;         /* 0x04 */
    u8 second;         /* 0x05 */
    u8 pad_06[2];      /* 0x06 */
    u32 total_seconds; /* 0x08 */
    s16 day;           /* 0x0C */
    u16 pad_0E;        /* 0x0E */
} CoreWorldTimeClock;  /* 0x10 */

typedef struct {
    u8 pad_00[0x40];       /* 0x00 */
    sceVu0FVECTOR fog_vec; /* 0x40 */
    s32 fog_rgb[4];        /* 0x50 */
    u8 pad_60[0x40];       /* 0x60 */
} CoreWorldLightEnv;       /* 0xA0 */

typedef struct {
    u8 pad_00[0x80];          /* 0x000 */
    CoreWorldLightEnv env;    /* 0x080 */
    u8 sky_lighting_enabled;  /* 0x120 */
} CoreWorldLightStageControl;

typedef struct {
    sceVu0FMATRIX mat; /* 0x00 */
    u8 pad_40[0x60];   /* 0x40 */
} CoreOmdPartNode;     /* 0xA0 */

typedef struct {
    u8 pad_00[0x0A]; /* 0x00 */
    u16 strip_count; /* 0x0A */
    u32 pad_0C;      /* 0x0C */
} CoreOmdMeshSlot;   /* 0x10 */

typedef struct {
    s32 tag_word;    /* 0x00 */
    u8 pad_04[0x7C]; /* 0x04 */
} CoreOmdStripHeader; /* 0x80 */

typedef struct {
    f32 pos[4];    /* 0x00 */
    f32 normal[4]; /* 0x10 */
    f32 stq[4];    /* 0x20 */
    f32 color[4];  /* 0x30 */
} CoreOmdVertexPacket; /* 0x40 */

typedef struct {
    u8 pad_00[0x06];            /* 0x000 */
    u16 mesh_count;             /* 0x006 */
    u8 pad_08[0xD8];            /* 0x008 */
    CoreOmdPartNode *part_nodes; /* 0x0E0 */
    u8 pad_E4[0x0C];            /* 0x0E4 */
    CoreOmdMeshSlot *omd_slots; /* 0x0F0 */
    u8 pad_F4[0x40];            /* 0x0F4 */
    u8 *alt_packet_data;        /* 0x134 */
} CoreOmdEffectModel;

extern CoreWorldTimeClock game_clock_state;
extern CoreWorldLightStageControl *stage_control;
extern sceVu0FMATRIX identity_matrix;
extern sceVu0FMATRIX model_light_dir_matrix;
extern sceVu0FMATRIX entity_color_matrix;
extern sceVu0FMATRIX stage_saved_light_dir_matrix;
extern sceVu0FMATRIX stage_saved_color_matrix;
extern f32 stage_default_fog_vec[];
extern s32 stage_default_fog_rgb[];
extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
extern sceVu0FVECTOR sky_hour_color_table[CORE_SKY_HOURS_PER_DAY];
extern f32 sin_cos_table[];
extern u32 game_frame_counter;
extern u32 gs_tex2_packet[];

extern void GifDma_SendChainWithTag(u32 addr, u32 qwc);

void core_gs_set_tex2(s32 psm, s32 cbp, s32 cpsm, s32 csm, s32 csa, s32 cld, s32 context);
void core_advance_clock_to_time(s32 hour, s32 minute, s32 second);
void core_step_world_lighting(void);
void core_apply_omd_point_light(CoreOmdEffectModel *model, u8 *packet_data, f32 *light_pos, f32 *light_color);
void core_wave_omd_packet_uv(CoreOmdEffectModel *model, u8 *packet_data, s32 period, f32 amplitude);
void core_wave_omd_packet_normal_y(CoreOmdEffectModel *model, u8 *packet_data, s32 period, f32 amplitude);
void core_set_omd_packet_color(CoreOmdEffectModel *model, u8 *packet_data, void *color);

#endif
