/* Enemy particle pack loader, pool slot allocator, and burst/converge callbacks. */
#include "common.h"
#include "enemy/enemy_particle_spawn.h"
#include <math.h>

static f32 enemy_particle_wrap_angle(f32 angle) {
    if (angle > PI) {
        return angle - TWO_PI;
    }
    if (angle < -PI) {
        return angle + TWO_PI;
    }
    return angle;
}

static void enemy_particle_init_burst_motion(EnemyParticleSlot *particle) {
    f32 target_scale;

    particle->timer = 0x3C;
    particle->work.burst.speed = particle->scale[0];
    particle->work.burst.accel = particle->scale[1];
    particle->work.burst.rot_speed = particle->rot[2];
    particle->work.burst.cos_pitch = cosf(particle->rot[0]);
    particle->work.burst.sin_pitch = sinf(particle->rot[0]);
    particle->work.burst.cos_yaw = cosf(particle->rot[1]);
    particle->work.burst.sin_yaw = sinf(particle->rot[1]);
    target_scale = particle->scale[2];
    particle->active = 1;
    particle->scale[0] = target_scale;
    particle->scale[1] = target_scale;
}

static void enemy_particle_step_burst_visuals(EnemyParticleSlot *particle) {
    u32 timer;
    f32 next_scale;
    f32 color_delta;
    f32 next_color;

    particle->rot[2] = enemy_particle_wrap_angle(particle->rot[2] + particle->work.burst.rot_speed);
    timer = particle->timer;
    next_scale = particle->scale[2] + ((f32)(0x3CU - timer) * 0.01f);
    particle->scale[0] = next_scale;
    particle->scale[1] = next_scale;
    particle->scale[2] = next_scale;
    color_delta = (timer < 0x1FU) ? -5.0f : 1.0f;
    next_color = particle->color[2] + color_delta;
    particle->color[0] = next_color;
    particle->color[1] = next_color;
    particle->color[2] = next_color;
}

u8 *enemy_particle_load_model_pack(u8 *pool_ptr) {
    EnemyParticlePackHeader *header = (EnemyParticlePackHeader *)pool_ptr;
    EnemyParticlePackSlot *slots;
    u8 *arena_cursor;
    u8 *cursor;
    s32 i;

    save_cd_read_entry(1, pool_ptr, 0, 1);
    slots = (EnemyParticlePackSlot *)(header + 1);
    arena_cursor = pool_ptr + header->arena_offset;
    cursor = (u8 *)(slots + header->model_count);

    for (i = 0; i < header->model_count; i++) {
        EntityModelSlot *model = &entity_model_slots[slots[i].slot_index];

        if (slots[i].has_op2 != 0) {
            cursor = gfx_bind_op2_model(cursor, model);
            cursor = gfx_alloc_and_bind_anim_clip(cursor, model, &arena_cursor);
        } else {
            cursor = gfx_bind_tp2_model_with_arena(cursor, model, &arena_cursor);
        }
    }

    tex_table_base_ptr = (char *)cursor;
    Texture_UploadTable(cursor, 1);
    return arena_cursor;
}

void *effect_spawn_particle(s32 model_slot, s32 type, f32 *pos, f32 *vel, void *scale, void *color) {
    EnemyParticleSlot *pool = memory_work_buf_primary;
    EnemyParticleSlot *pool_end = &pool[0x200];
    EnemyParticleSlot *particle = &pool[enemy_particle_alloc_cursor];
    s32 step_count = 0;

    while (particle->active_id != 0) {
        step_count++;
        if (step_count >= 0x200) {
            return NULL;
        }
        particle++;
        if (particle >= pool_end) {
            particle = pool;
        }
    }

    enemy_particle_alloc_cursor = step_count;
    Memory_ZeroWords(particle, 0x24);
    particle->type = type;
    particle->active_id = (s16)(step_count + 1);
    particle->model = &entity_model_slots[model_slot];
    Vector_Copy(particle->pos, pos);
    Vector_Copy(particle->rot, vel);
    Vector_Copy(particle->scale, scale);
    Vector_Copy(particle->color, color);
    item_w44_c_copy_block64(&effect_particle_params, &particle->duration);
    particle->attr_flag = particle->attr_byte;
    particle_dispatch_init((ParticleEffect *)particle);
    return particle;
}

void enemy_particle_converge_update(EnemyParticleSlot *particle) {
    particle->pos[0] += (particle->work.origin[0] - particle->pos[0]) / 30.0f;
    particle->pos[1] += (particle->work.origin[1] - particle->pos[1]) / 30.0f;
    particle->pos[2] += (particle->work.origin[2] - particle->pos[2]) / 30.0f;
    particle->rot[2] = enemy_particle_wrap_angle(particle->rot[2] + 0.1f);
}

void enemy_particle_burst_init_a(EnemyParticleSlot *particle) {
    ParticleColorVec default_color = enemy_particle_default_color;

    Vector_Copy(particle->color, default_color.vec);
    enemy_particle_init_burst_motion(particle);
}

void enemy_particle_burst_update_a(EnemyParticleSlot *particle) {
    f32 speed = particle->work.burst.speed;
    f32 horiz_speed = speed * particle->work.burst.cos_pitch;

    particle->pos[0] -= horiz_speed * particle->work.burst.sin_yaw;
    particle->pos[1] -= speed * particle->work.burst.sin_pitch;
    particle->pos[2] -= horiz_speed * particle->work.burst.cos_yaw;
    particle->work.burst.speed += particle->work.burst.accel;
    enemy_particle_step_burst_visuals(particle);
}

void enemy_particle_radial_burst_init(EnemyParticleSlot *particle) {
    enemy_particle_init_burst_motion(particle);
}

void enemy_particle_radial_burst_update(EnemyParticleSlot *particle) {
    f32 speed = particle->work.burst.speed;
    f32 horiz_speed = speed * particle->work.burst.cos_pitch;
    f32 vert_step = speed * particle->work.burst.sin_pitch;
    f32 x_step = horiz_speed * particle->work.burst.sin_yaw;

    if (speed > 0.0f) {
        particle->pos[0] -= x_step;
        particle->pos[1] -= vert_step;
    } else {
        particle->pos[0] += x_step;
        particle->pos[1] += vert_step;
    }
    particle->pos[2] -= horiz_speed * particle->work.burst.cos_yaw;
    particle->work.burst.speed += particle->work.burst.accel;
    enemy_particle_step_burst_visuals(particle);
}

void enemy_particle_param_init(EnemyParticleSlot *particle) {
    particle->active = 1;
    particle->timer = (u32)particle->duration;
    particle->attr_flag &= (u8)(particle->param_flags | ~1U);
}
