/* Player render work initialization and camera vector reset. */
#ifndef ER_CORE_CORE_W43_I_H
#define ER_CORE_CORE_W43_I_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} CoreW43ICamera;

typedef struct {
    u8 pad_00[0x90];   /* 0x000 */
    sceVu0FVECTOR pos; /* 0x090 */
    sceVu0FVECTOR rot; /* 0x0A0 */
    u8 pad_B0[0x64];   /* 0x0B0 */
    f32 radius;        /* 0x114 */
    f32 height;        /* 0x118 */
    u8 pad_11C[0x64];  /* 0x11C */
} CoreW43IActor;

typedef struct {
    CoreW43IActor *actor; /* 0x000 */
    u8 pad_04[0x60];      /* 0x004 */
    s16 health;           /* 0x064 */
    u8 pad_66[0x11A];     /* 0x066 */
} CoreW43IActorSlot;

typedef struct {
    sceVu0FMATRIX camera_matrix;   /* 0x000 */
    u8 pad_40[0x40];               /* 0x040 */
    sceVu0FVECTOR cam_vec_a;       /* 0x080 */
    sceVu0FVECTOR cam_vec_b;       /* 0x090 */
    sceVu0FVECTOR cam_vec_c;       /* 0x0A0 */
    sceVu0FVECTOR cam_vec_d;       /* 0x0B0 */
    u8 pad_C0[0x03];               /* 0x0C0 */
    u8 state_flag_c3;              /* 0x0C3 */
    u8 pad_C4[0x04];               /* 0x0C4 */
    s16 state_flag_c8;             /* 0x0C8 */
    u8 pad_CA[0x02];               /* 0x0CA */
    s16 state_flag_cc;             /* 0x0CC */
    s16 state_flag_ce;             /* 0x0CE */
    u8 pad_D0[0x08];               /* 0x0D0 */
    CoreW43IActor *platform_actor; /* 0x0D8 */
    f32 radius;                    /* 0x0DC */
    f32 height;                    /* 0x0E0 */
    f32 eye_height_offset;         /* 0x0E4 */
    s32 state_flag_e8;             /* 0x0E8 */
    f32 tilt_angle;                /* 0x0EC */
    u8 pad_F0[0x04];               /* 0x0F0 */
    f32 cam_dist_f4;               /* 0x0F4 */
    u8 pad_F8[0x08];               /* 0x0F8 */
    u8 state_block[0x40];          /* 0x100 */
    u8 pad_140[0x26];              /* 0x140 */
    s16 state_flag_166;            /* 0x166 */
    u8 pad_168[0x08];              /* 0x168 */
    s16 state_flag_170;            /* 0x170 */
    u8 pad_172[0x8E];              /* 0x172 */
} CoreW43IRenderWork;

typedef struct {
    u8 pad_00[0x06];  /* 0x000 */
    u16 player_hp;    /* 0x006 */
    u8 pad_08[0x284]; /* 0x008 */
} CoreW43IGameWork;

extern sceVu0FMATRIX identity_matrix;
extern CoreW43ICamera game_camera;
extern CoreW43IRenderWork player_render_work;
extern CoreW43IActorSlot player_actor_slot;
extern CoreW43IActor player_actor_data;
extern CoreW43IGameWork game_work_state;

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void game_loop_c_set_render_masks(void);

void core_w43_i_init_player_render(void);
void core_w43_i_reset_camera_vectors(void);

#endif
