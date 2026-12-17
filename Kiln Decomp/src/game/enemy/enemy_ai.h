/* Enemy debug menu handlers, shockwave push fields, and particle effects. */
#ifndef ER_ENEMY_ENEMY_AI_H
#define ER_ENEMY_ENEMY_AI_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "enemy/enemy_ops.h"
#include "entity/entity_ops.h"

typedef struct {
    EnemyDebugMenu base; /* 0x00 */
    s32 sub_selected;    /* 0x10 */
} EnemyDebugPanel;

typedef struct {
    char *label; /* 0x00 */
    void *value; /* 0x04 */
    u16 step;    /* 0x08 */
    u16 flags;   /* 0x0A */
    s32 max_val; /* 0x0C */
} EnemyDebugEditField;

typedef struct {
    u8 pad00[0x190]; /* 0x000 */
    u16 flags[8];    /* 0x190 */
} EnemyDebugFlags;

typedef struct {
    u16 values_a[8];    /* 0x00 */
    struct {
        u16 low;
        u16 high;
    } pairs[8];         /* 0x10 */
} EnemyDebugParamGroup; /* 0x30 */

typedef struct {
    u8 pad00[0x10];                 /* 0x00 */
    EnemyDebugParamGroup groups[8]; /* 0x10 */
} EnemyDebugParamTable;

typedef struct {
    u8 pad00[0x0C];  /* 0x00 */
    f32 tune_scale;  /* 0x0C */
} EnemyDebugTuneData;

typedef struct {
    f32 x;
    f32 angle;
    f32 z;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} EnemyDebugTransform;

typedef struct {
    u8 pad00[0x90];       /* 0x000 */
    f32 pos[4];           /* 0x090 */
    f32 rot[4];           /* 0x0A0 */
    f32 scale[4];         /* 0x0B0 */
    u8 padC0[0x3C];       /* 0x0C0 */
    f32 (*saved_pose)[4]; /* 0x0FC */
    u8 pad100[0x5C];      /* 0x100 */
    f32 tune_scale;       /* 0x15C */
} EnemyDebugActor;

typedef struct {
    EnemyDebugActor *actor;        /* 0x000 */
    s16 state;                     /* 0x004 */
    u8 pad06[0x74];                /* 0x006 */
    u16 hit_state;                 /* 0x07A */
    u8 pad7C[0xBC];                /* 0x07C */
    EnemyDebugTransform transform; /* 0x138 */
} EnemyDebugCtrl;

typedef struct {
    sceVu0FVECTOR vec;
} ParticleColorVec;

typedef struct {
    s8 active_id;   /* 0x00 */
    s8 type;        /* 0x01 */
    u8 pad02[2];    /* 0x02 */
    f32 strength;   /* 0x04 */
    f32 radius;     /* 0x08 */
    s32 timer;      /* 0x0C */
    f32 pos[4];     /* 0x10 */
    f32 dir[4];     /* 0x20 */
    s32 duration;   /* 0x30 */
    u8 pad34[0x0C]; /* 0x34 */
} ShockwaveEffect;  /* 0x40 */

typedef void (*ShockwaveCallback)(ShockwaveEffect *wave);

typedef struct {
    s16 active_id;          /* 0x00 */
    s8 sub_state;           /* 0x02 */
    u8 attr_flag;           /* 0x03 */
    EntityModelSlot *model; /* 0x04 */
    s32 type;               /* 0x08 */
    s32 timer;              /* 0x0C */
    f32 pos[4];             /* 0x10 */
    f32 vel[4];             /* 0x20 */
    f32 rot[4];             /* 0x30 */
    f32 color[4];           /* 0x40 */
    s32 angle;              /* 0x50 */
    u8 pad54[0x1A];         /* 0x54 */
    u8 attr_byte;           /* 0x6E */
    u8 pad6F;               /* 0x6F */
    f32 origin[4];          /* 0x70 */
    u8 pad80[0x10];         /* 0x80 */
} ParticleEffect;           /* 0x90 */

typedef void (*ParticleCallback)(ParticleEffect *particle);

void enemy_debug_menu_edit_flags(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl, EnemyDebugFlags *flags);
void enemy_debug_menu_edit_params(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl, EnemyDebugParamTable *params);
void enemy_debug_menu_edit_scale(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl, EnemyDebugTuneData *tune_data);
void enemy_debug_menu_edit_transform(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl);
void enemy_debug_menu_edit_hit_state(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl);
void enemy_debug_menu_reset_pose(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl);
void enemy_debug_menu_noop(void);

void shockwave_update_all(void);
void shockwave_init_none(void);
void shockwave_init_expand_3d(ShockwaveEffect *wave);
void shockwave_init_ring_rise(ShockwaveEffect *wave);
void shockwave_init_ring_fade(ShockwaveEffect *wave);
void shockwave_update_push_3d(ShockwaveEffect *wave);
void shockwave_update_expand_3d(ShockwaveEffect *wave);
void shockwave_update_ring_rise(ShockwaveEffect *wave);
void shockwave_update_ring_fade(ShockwaveEffect *wave);
void shockwave_clear_all(void);

void particle_dispatch_init(ParticleEffect *particle);
void particle_update_all(void);
void particle_init_flash(ParticleEffect *particle);
void particle_update_noop(void);
void particle_init_orbit(ParticleEffect *particle);
void particle_update_reset_color(ParticleEffect *particle);

extern EnemyDebugEditField enemy_debug_flag_edit_fields[];
extern EnemyDebugEditField enemy_debug_element_param_fields[];
extern s32 pad_debug_buttons_held;
extern s32 pad_debug_buttons_pressed;
extern s32 enemy_debug_int4_fmt[];
extern TunerF32Field enemy_debug_tune_scale_fields[];
extern TunerF32Field enemy_debug_transform_fields[];
extern EnemyDebugTransform enemy_debug_transform;
extern ShockwaveEffect enemy_shockwave_pool[32];
extern ShockwaveCallback shockwave_update_callbacks[];
extern f32 game_camera[];
extern f32 sin_cos_table[];
extern ParticleCallback particle_init_funcs[];
extern ParticleCallback enemy_particle_update_funcs[];

#endif
