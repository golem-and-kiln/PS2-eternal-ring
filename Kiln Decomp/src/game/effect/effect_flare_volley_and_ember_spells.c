/* Flare burst, fan volley, pulsing bolt, and shimmer ember spell update handlers. */
#include "common.h"
#include "effect/effect_flare_volley_and_ember_spells.h"
#include <math.h>
#include <stdlib.h>

void effect_radial_spark_explosion_update(EffectFlareVolleySpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectFlareVolleyVec4 work_scale;
    EffectFlareVolleyVec4 work_color;
    f32 spark_scale;
    f32 spark_speed;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_127_128_vec4;

    effect_particle_params.ctrl.raw = 0x10U;
    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 0xA;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[1] = 32.0f;
    effect_particle_extra.color[2] = 32.0f;
    work_color.vec[0] = 192.0f;
    work_color.vec[1] = 96.0f;
    work_color.vec[2] = 96.0f;

    for (i = 0; i < 24; i++) {
        spark_scale = (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 0.75f) + 0.25f;
        work_scale.vec[0] = spark_scale;
        work_scale.vec[1] = spark_scale;
        work_scale.vec[2] = spark_scale;

        work_vel[2] = ((f32)i * 6.2831854820251465f) * 0.0625f;
        spark_speed = (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.0f) + 2.0f;
        effect_particle_extra.param_00 = spark_speed;
        effect_particle_extra.param_04 = (spark_speed * -0.25f) / (f32)effect_particle_params.life;
        effect_spawn_particle(2, 0xC, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    effect_particle_params.ctrl.raw = 0x10U;
    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 0xA;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[1] = 96.0f;
    effect_particle_extra.color[2] = 96.0f;
    work_color.vec[0] = 192.0f;
    work_color.vec[1] = 144.0f;
    work_color.vec[2] = 144.0f;

    for (i = 0; i < 8; i++) {
        spark_scale = (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 0.25f) + 0.1f;
        work_scale.vec[0] = spark_scale;
        work_scale.vec[1] = spark_scale;
        work_scale.vec[2] = spark_scale;

        work_vel[2] = ((f32)i * 6.2831854820251465f) * 0.0625f;
        spark_speed = (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.0f) + 2.0f;
        effect_particle_extra.param_00 = spark_speed;
        effect_particle_extra.param_04 = (spark_speed * -0.25f) / (f32)effect_particle_params.life;
        effect_spawn_particle(0x25, 0xC, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    effect_particle_extra.param_10 = 0.0f;
    effect_particle_params.ctrl.raw = 0x10U;
    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 8;
    effect_particle_extra.color[0] = 0.0f;
    effect_particle_extra.color[1] = 64.0f;
    effect_particle_extra.color[2] = 64.0f;
    effect_particle_params.ctrl.bytes[2] = 4U;

    work_color.vec[0] = 0.0f;
    work_color.vec[1] = 0.0f;
    work_color.vec[2] = 0.0f;
    work_vel[0] = 0.0f;
    work_vel[1] = 0.0f;
    work_vel[2] = 0.0f;
    work_vel[3] = 1.0f;
    work_scale.vec[0] = 1.0f;
    work_scale.vec[1] = 4.0f;
    effect_spawn_particle(0xC, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);

    work_scale.vec[0] = 0.5f;
    work_scale.vec[1] = 3.0f;
    effect_spawn_particle(0xC, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);

    effect_particle_params.life = 0xF;
    effect_particle_params.ctrl.raw = 0x10U;
    effect_particle_params.fade = 8;
    effect_particle_extra.param_10 = 0.0f;
    effect_particle_extra.color[0] = 192.0f;
    effect_particle_extra.color[1] = 80.0f;
    effect_particle_extra.color[2] = 64.0f;
    work_color.vec[0] = 64.0f;
    work_color.vec[1] = 64.0f;
    work_color.vec[2] = 32.0f;

    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 2.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);

    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 4.0f;
    effect_spawn_particle(0x22, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);

    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 3.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);
}

void effect_flare_ring_burst_update(EffectFlareVolleySpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectFlareVolleyVec4 work_scale;
    EffectFlareVolleyVec4 work_color;

    effect_particle_extra.param_10 = 0.0f;
    work_scale = effect_scale_one_vec4;
    work_color = effect_color_127_128_vec4;

    effect_particle_params.life = 8;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.color[0] = 160.0f;
    effect_particle_extra.color[1] = 176.0f;
    effect_particle_extra.color[2] = 192.0f;

    work_vel[0] = 0.0f;
    work_vel[1] = 0.0f;
    work_vel[2] = 0.0f;
    work_vel[3] = 1.0f;
    work_color.vec[0] = 64.0f;
    work_color.vec[1] = 64.0f;
    work_color.vec[2] = 96.0f;

    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 2.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);

    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 4.0f;
    effect_spawn_particle(0x22, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);

    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 3.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);
}

void effect_fan_volley_spell_update(EffectFlareVolleySpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectFlareVolleySpell *spawned;
    f32 yaw_angle;

    if (spell->timer == 0x28U) {
        effect_particle_params.life = 3;
        effect_w29_b_spawn_spell(0xD, spell->pos, spell->rot, spell->kind, 0U);
    }

    if ((spell->timer < 0x19U) && ((spell->timer & 7U) == 0U)) {
        Vector_Copy(work_rot, spell->rot);
        yaw_angle = spell->rot[1] + (1.5707963705062866f - ((f32)(spell->timer >> 3) * 0.7853982f));
        if (yaw_angle < -3.1415927410125732f) {
            yaw_angle += 6.2831854820251465f;
        } else if (yaw_angle > 3.1415927410125732f) {
            yaw_angle -= 6.2831854820251465f;
        }
        work_rot[1] = yaw_angle;
        work_rot[0] = spell->rot[0] + 0.5235988f;

        spawned = effect_w29_b_spawn_spell(5, spell->pos, work_rot, spell->kind, spell->flags);
        spawned->meta = spell->meta;
    }
}

void effect_pulsing_bolt_spell_update(EffectFlareVolleySpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectFlareVolleyVec4 work_scale;
    EffectFlareVolleyVec4 work_color;
    EffectFlareVolleyActor *target_actor;
    EffectFlareVolleySpell *spawned;
    f32 pulse_scale;
    s32 hit_flags;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_127_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);

    if (spell->timer < 3U) {
        return;
    }

    effect_spell_state_funcs[0](spell);
    hit_flags = effect_check_spell_hit(spell, 2, 1.0f);
    if (hit_flags != 0) {
        spell->timer = 1U;
        if (((hit_flags & 0x200) != 0) && (spell->target != NULL)) {
            target_actor = spell->target->actor;
            effect_particle_extra.param_00 = target_actor->height;
            spawned = effect_w29_b_spawn_spell(6, target_actor->pos, target_actor->rot, spell->kind, spell->flags);
            spawned->meta = spell->meta;
        }
        return;
    }

    effect_particle_params.life = 0x10;
    effect_particle_params.fade = 0xF;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_00 = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_10 = 0.0f;
    effect_particle_extra.color[0] = 0.0f;
    effect_particle_extra.color[1] = 16.0f;
    effect_particle_extra.color[2] = 127.0f;
    work_color.vec[0] = 16.0f;
    work_color.vec[1] = 64.0f;
    work_color.vec[2] = 96.0f;

    Vector_Copy(work_vel, spell->rot);
    work_vel[0] = -work_vel[0];
    work_scale.vec[0] = 1.0f;
    work_scale.vec[1] = 1.0f;
    effect_spawn_particle(0xB, 0x15, spell->pos, work_vel, work_scale.vec, work_color.vec);

    effect_particle_params.life = 1;
    effect_particle_params.fade = 1;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    work_color.vec[0] = 64.0f;
    work_color.vec[1] = 128.0f;
    work_color.vec[2] = 160.0f;

    pulse_scale = ((sinf((((f32)(game_frame_counter & 0xFU) * 0.0625f) * 6.2831854820251465f) + -3.1415927410125732f) + 2.0f) * 0.25f) + 1.0f;
    work_scale.vec[0] = pulse_scale;
    work_scale.vec[1] = pulse_scale;
    work_scale.vec[2] = pulse_scale;
    effect_spawn_particle(0x22, 9, spell->pos, spell->rot, work_scale.vec, work_color.vec);

    if ((spell->burst_flags & 0xC0U) == 0x40U) {
        spell->burst_flags |= 0x80U;
        effect_particle_params.life = 0x12;
        effect_particle_params.fade = 9;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 64.0f;
        effect_particle_extra.color[1] = 160.0f;
        effect_particle_extra.color[2] = 192.0f;
        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = 3.0f;
        work_color.vec[0] = 0.0f;
        work_color.vec[1] = 64.0f;
        work_color.vec[2] = 64.0f;
        effect_spawn_particle(0x17, 0x10, spell->pos, spell->rot, work_scale.vec, work_color.vec);
    }
}

void effect_shimmer_ember_cloud_update(EffectFlareVolleySpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectFlareVolleyVec4 work_scale;
    EffectFlareVolleyVec4 work_color;
    f32 ember_speed;
    f32 spark_scale;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_127_128_vec4;

    if (((spell->timer - 0x14U) < 0x32U) && ((spell->timer & 7U) == 0U)) {
        effect_particle_extra.param_00 = 1.0f;
        effect_particle_params.life = (s32)spell->timer;
        effect_particle_params.fade = 0x15;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_04 = 0.1f;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 255.0f;
        effect_particle_extra.color[1] = 255.0f;
        effect_particle_extra.color[2] = 255.0f;
        work_vel[2] = 3.1415927410125732f - (wind_spell_jitter_table[(u8)game_frame_counter] * 6.2831854820251465f);
        effect_spawn_particle(5, 0xF, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    if (spell->timer == 0x64U) {
        for (i = 0; i < 6; i++) {
            effect_particle_params.life = 0x3C;
            effect_particle_params.param_0C = (s32)spell->pos[1];
            effect_particle_params.fade = 0x1E;
            effect_particle_params.param_08 = 0x5F;
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.0f) + 6.0f;
            effect_particle_extra.param_10 = spell->scale * ((((f32)(rand() & 0xFFFF) * 0.000015258789f) * 0.8f) + 0.2f);
            work_vel[0] = ((f32)(rand() & 0xFFFF) * 0.000015258789f) * 3.1415927410125732f;
            work_vel[1] = ((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.2831854820251465f;
            work_pos[0] = spell->pos[0] + (spell->scale * (30.0f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 60.0f)));
            work_pos[1] = spell->pos[1] + (spell->scale * (30.0f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 60.0f)));
            work_pos[2] = spell->pos[2] + (spell->scale * (30.0f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 60.0f)));

            work_scale.vec[0] = 0.0f;
            work_scale.vec[1] = 0.0f;
            work_scale.vec[2] = 0.0f;
            work_color.vec[0] = 64.0f;
            work_color.vec[1] = 64.0f;
            work_color.vec[2] = 64.0f;
            effect_particle_extra.color[0] = 255.0f;
            effect_particle_extra.color[1] = 255.0f;
            effect_particle_extra.color[2] = 255.0f;
            effect_spawn_particle((rand() % 2) + 0x11, 0x1B, work_pos, work_vel, work_scale.vec, work_color.vec);
        }
    }

    if (spell->timer < 5U) {
        for (i = 0; i < 2; i++) {
            effect_particle_params.life = 0x28;
            effect_particle_params.fade = 0xA;
            effect_particle_params.ctrl.raw = 0U;
            work_vel[0] = ((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.2831854820251465f;
            work_vel[1] = ((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.2831854820251465f;
            work_scale.vec[0] = spell->scale * 6.0f;
            work_scale.vec[1] = 0.0f;
            ember_speed = spell->scale * ((((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.0f) + 4.0f);
            effect_particle_extra.param_00 = ember_speed;
            effect_particle_extra.param_04 = (f32)((f64)ember_speed * effect_ember_accel_scale_dp);
            effect_particle_extra.param_08 = ((f32)(rand() & 0xFFFF) * 0.000015258789f) * 0.3926991f;
            work_color.vec[0] = 127.0f;
            work_color.vec[1] = 127.0f;
            work_color.vec[2] = 127.0f;
            effect_particle_extra.color[0] = 255.0f;
            effect_particle_extra.color[1] = 255.0f;
            effect_particle_extra.color[2] = 255.0f;
            effect_spawn_particle(0x21, 0x14, spell->pos, work_vel, work_scale.vec, work_color.vec);
        }
    }

    if (((f32)(rand() & 0xFFFF) * 0.000015258789f) >= 0.95f) {
        effect_particle_params.life = 0x10;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_00 = 0.0f;
        effect_particle_extra.color[0] = 255.0f;
        effect_particle_extra.color[1] = 255.0f;
        effect_particle_extra.color[2] = 255.0f;
        Vector_Copy(work_pos, spell->pos);
        work_pos[0] += 64.0f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 128.0f);
        work_pos[1] += 64.0f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 128.0f);
        work_pos[2] += 64.0f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 128.0f);

        work_scale.vec[0] = 0.0f;
        spark_scale = (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 0.5f) + 0.5f;
        work_scale.vec[1] = spark_scale;
        work_scale.vec[2] = spark_scale;
        work_color.vec[0] = 0.0f;
        work_color.vec[1] = 0.0f;
        work_color.vec[2] = 0.0f;
        effect_spawn_particle(0x21, 0x10, work_pos, work_vel, work_scale.vec, work_color.vec);
    }
}
