/* Scratchpad GIF primitive drawers, spell slot/tick dispatch, and gust spell handlers. */
#ifndef ER_EFFECT_EFFECT_PRIM_AND_SPELL_DISPATCH_H
#define ER_EFFECT_EFFECT_PRIM_AND_SPELL_DISPATCH_H

#include "common.h"
#include "eeregs.h"
#include "gfx/gs.h"
#include <libvu0.h>

#define EFFECT_PRIM_SPR_WORK        ((EffectPrimSprWork *)EE_SPR_BASE)
#define EFFECT_PRIM_AD_TAG_REGS     0x10004000U
#define EFFECT_PRIM_REG_AD          0x0EU
#define EFFECT_PRIM_FLAT_REGS       0x41U
#define EFFECT_PRIM_TEX_REGS        0x412U
#define EFFECT_PRIM_GS_REG_TEXCLUT  0x1CULL
#define EFFECT_PRIM_SPELL_SLOT_MAX  0x200

typedef struct {
    sceVu0FVECTOR vec;
} EffectPrimVec4;

typedef struct {
    u32 word0; /* 0x00 */
    u32 word1; /* 0x04 */
    u32 word2; /* 0x08 */
    u32 word3; /* 0x0C */
} EffectPrimSprGifTag;

typedef struct {
    s32 rgba[4]; /* 0x00 */
    s32 xyz[4];  /* 0x10 */
} EffectPrimSprFlatVertex;

typedef struct {
    f32 st_s;   /* 0x00 */
    f32 st_t;   /* 0x04 */
    f32 st_q;   /* 0x08 */
    u32 st_pad; /* 0x0C */
    s32 rgba_r; /* 0x10 */
    s32 rgba_g; /* 0x14 */
    s32 rgba_b; /* 0x18 */
    s32 rgba_a; /* 0x1C */
    s32 xyz_x;  /* 0x20 */
    s32 xyz_y;  /* 0x24 */
    s32 xyz_z;  /* 0x28 */
    s32 xyz_f;  /* 0x2C */
} EffectPrimSprTexturedVertex;

typedef struct {
    u8 pad_00[0x90];                  /* 0x00 */
    EffectPrimSprGifTag prim_tag;     /* 0x90 */
    EffectPrimSprGifTag tex_setup_tag; /* 0xA0 */
    EffectPrimSprGifTag tex_clut_tag; /* 0xB0 */
    u8 pad_C0[0x20];                  /* 0xC0 */
    u32 pkt_cursor;                   /* 0xE0 */
    u32 tex_pkt_cursor;               /* 0xE4 */
} EffectPrimSprWork;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} EffectPrimCamera;

typedef struct {
    u16 slot_count;   /* 0x00 */
    u16 prop_count;   /* 0x02 */
    u16 active_slots; /* 0x04 */
} EffectPrimStageControl;

typedef struct {
    u16 pad_00; /* 0x00 */
    u16 flags;  /* 0x02 */
} EffectPrimActorData;

typedef struct {
    EffectPrimActorData *actor; /* 0x000 */
    u16 active;                 /* 0x004 */
    u8 pad_06;                  /* 0x006 */
    u8 slot_active;             /* 0x007 */
    u8 pad_08[0x52];            /* 0x008 */
    u8 status_flags;            /* 0x05A */
    u8 pad_5B[0x09];            /* 0x05B */
    s16 health;                 /* 0x064 */
    u8 pad_66[0x11A];           /* 0x066 */
} EffectPrimActorSlot;

typedef struct {
    u8 pad_00[0x50]; /* 0x00 */
    f32 pos[4];      /* 0x50 */
} EffectPrimTargetView;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    union {
        u32 raw;
        u8 bytes[4];
    } ctrl;       /* 0x1C */
} EffectPrimParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectPrimParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x14]; /* 0x1C */
    f32 speed;       /* 0x30 */
    u8 pad_34[0x1C]; /* 0x34 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectPrimSpellSlot;

typedef void (*EffectPrimSpellStateFunc)(EffectPrimSpellSlot *spell);

extern s32 display_context_state;
extern u32 spr_dma_buffers[2];
extern EffectPrimCamera game_camera;
extern EffectPrimStageControl *stage_control;
extern EffectPrimActorSlot active_actor_slots[0x40];
extern EffectPrimActorSlot *effect_targetable_actor_slots[];
extern s32 effect_targetable_actor_count;
extern EffectPrimSpellSlot menu_spell_slots[EFFECT_PRIM_SPELL_SLOT_MAX];
extern EffectPrimSpellStateFunc effect_spell_update_funcs[];
extern EffectPrimSpellStateFunc effect_spell_state_funcs[];
extern EffectPrimParticleParams effect_particle_params;
extern EffectPrimParticleExtra effect_particle_extra;
extern const EffectPrimVec4 effect_scale_one_vec4;
extern const EffectPrimVec4 effect_color_128_vec4;
extern f32 effect_last_spawn_pos[];
extern f32 wind_spell_jitter_table[];
extern u32 game_frame_counter;

extern void GifDma_SendSprChain(u32 addr, u32 qwc);
extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_fix, s32 context);
extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void Vector_Copy(void *dst, void *src);
extern void item_calc_aim_angles(f32 *target_pos, f32 *src_pos, f32 *out_yaw, f32 *out_pitch);
extern void effect_w33_c_copy_camera_ground_pos(void);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern s32 effect_check_spell_hit(EffectPrimSpellSlot *spell, s32 param, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void effect_draw_solid_rect(s32 pos_x, s32 pos_y, s32 width, s32 height, u32 color_rgb, s32 alpha);
void effect_draw_textured_quad_uniform(s32 *rgba, s32 (*coords)[4], u64 tex0, f32 *tex_uv, u32 prim);
void effect_draw_textured_quad_shaded(s32 *rgba0, s32 *rgba1, s32 *rgba2, s32 *rgba3, s32 (*coords)[4],
                                      u64 tex0, f32 *tex_uv, u32 prim);
EffectPrimSpellSlot *effect_alloc_spell_slot(s32 *out_slot_id);
s32 effect_check_target_in_view(EffectPrimTargetView *target, f32 *out_dist);
void effect_update_all_spells(void);
void effect_gust_spell_charge_update(EffectPrimSpellSlot *spell);
void effect_gust_spell_fly_update(EffectPrimSpellSlot *spell);

#endif
