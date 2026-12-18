/* Enemy particle pack loader, pool spawner, and burst/converge callbacks. */
#ifndef ER_ENEMY_ENEMY_PARTICLE_SPAWN_H
#define ER_ENEMY_ENEMY_PARTICLE_SPAWN_H

#include "common.h"
#include "core/game.h"
#include "enemy/enemy_ai.h"
#include "math/vu0.h"

typedef struct {
    s32 model_count;  /* 0x00 */
    s32 arena_offset; /* 0x04 */
    u32 pad08[2];     /* 0x08 */
} EnemyParticlePackHeader; /* 0x10 */

typedef struct {
    u8 slot_index; /* 0x00 */
    u8 pad01;      /* 0x01 */
    u8 has_op2;    /* 0x02 */
    u8 pad03[13];  /* 0x03 */
} EnemyParticlePackSlot; /* 0x10 */

typedef struct {
    u8 raw[0x40]; /* 0x00 */
} EnemyParticleTemplate;

typedef struct {
    s16 active_id;          /* 0x00 */
    s8 active;              /* 0x02 */
    u8 attr_flag;           /* 0x03 */
    EntityModelSlot *model; /* 0x04 */
    s32 type;               /* 0x08 */
    u32 timer;              /* 0x0C */
    f32 pos[4];             /* 0x10 */
    f32 rot[4];             /* 0x20 */
    f32 scale[4];           /* 0x30 */
    f32 color[4];           /* 0x40 */
    s32 duration;           /* 0x50 */
    u8 param_flags;         /* 0x54 */
    u8 pad55[0x19];         /* 0x55 */
    u8 attr_byte;           /* 0x6E */
    u8 pad6F;               /* 0x6F */
    union {
        f32 origin[3];      /* 0x70 */
        struct {
            f32 speed;      /* 0x70 */
            f32 accel;      /* 0x74 */
            f32 rot_speed;  /* 0x78 */
            f32 cos_pitch;  /* 0x7C */
            f32 sin_pitch;  /* 0x80 */
            f32 cos_yaw;    /* 0x84 */
            f32 sin_yaw;    /* 0x88 */
            f32 unused;     /* 0x8C */
        } burst;
    } work;                 /* 0x70 */
} EnemyParticleSlot;        /* 0x90 */

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern u8 *Texture_UploadTable(u8 *base, s32 upload);
extern void item_w44_c_copy_block64(void *src, void *dst);

extern s32 save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);
extern u8 *gfx_bind_tp2_model_with_arena(u8 *data, EntityModelSlot *model, u8 **arena_cursor);
extern u8 *gfx_bind_op2_model(u8 *data, EntityModelSlot *model);
extern u8 *gfx_alloc_and_bind_anim_clip(u8 *data, EntityModelSlot *model, u8 **arena_cursor);

extern EnemyParticleSlot memory_work_buf_primary[];
extern EnemyParticleTemplate effect_particle_params;
extern s32 enemy_particle_alloc_cursor;
extern const ParticleColorVec enemy_particle_default_color;

u8 *enemy_particle_load_model_pack(u8 *pool_ptr);
void *effect_spawn_particle(s32 model_slot, s32 type, f32 *pos, f32 *vel, void *scale, void *color);
void enemy_particle_converge_update(EnemyParticleSlot *particle);
void enemy_particle_burst_init_a(EnemyParticleSlot *particle);
void enemy_particle_burst_update_a(EnemyParticleSlot *particle);
void enemy_particle_radial_burst_init(EnemyParticleSlot *particle);
void enemy_particle_radial_burst_update(EnemyParticleSlot *particle);
void enemy_particle_param_init(EnemyParticleSlot *particle);

#endif
