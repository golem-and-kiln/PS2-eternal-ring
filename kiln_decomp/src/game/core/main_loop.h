/* Main boot, memory card check, stage loop, frame timers, display init, and arena reset. */
#ifndef ER_CORE_MAIN_LOOP_H
#define ER_CORE_MAIN_LOOP_H

#include "common.h"
#include "input/pad.h"
#include <libcdvd.h>
#include <libgraph.h>
#include <libvu0.h>

#define MAIN_MC_WAIT_STEPS    5
#define MAIN_MC_MIN_FREE_KB   100
#define MAIN_STAGE_NEW_GAME   0x47
#define MAIN_STAGE_ENDING     0x3E8
#define MAIN_MENU_EXIT_LOAD   (-2)

#define MAIN_CAM_MODE_GAME    0
#define MAIN_CAM_MODE_TRANS   1
#define MAIN_CAM_MODE_EVENT   2
#define MAIN_CAM_MODE_TITLE   3
#define MAIN_CAM_MODE_RELOAD  4

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} MainLoopSplitWord;

typedef struct {
    u8 pad_00[0x20];           /* 0x000 */
    s16 elem_effective_val[8]; /* 0x020 */
    u8 pad_30[0x60];           /* 0x030 */
    s16 elem_base_val[8];      /* 0x090 */
    u8 pad_A0[0x160];          /* 0x0A0 */
    s32 hud_status_cur;        /* 0x200 */
    s32 hud_status_prev;       /* 0x204 */
    u8 pad_208[0x06];          /* 0x208 */
    s16 frame_reset_flag;      /* 0x20E */
    u8 pad_210[0x04];          /* 0x210 */
    s8 clock_pause_b;          /* 0x214 */
    s8 area_mode_state;        /* 0x215 */
    s16 area_mode_timer;       /* 0x216 */
    u8 pad_218[0x02];          /* 0x218 */
    u8 cam_anchor_flag_a;      /* 0x21A */
    u8 cam_anchor_flag_b;      /* 0x21B */
    u8 pad_21C[0x50];          /* 0x21C */
    s8 pad_mode_locked;        /* 0x26C */
    s8 stream_load_state;      /* 0x26D */
    u8 pad_26E[0x04];          /* 0x26E */
    s16 cooldown_timers[8];    /* 0x272 */
    u16 prev_state_282;        /* 0x282 */
    s8 menu_mode_trigger;      /* 0x284 */
    u8 pad_285[0x07];          /* 0x285 */
    u16 cur_state_28C;         /* 0x28C */
    u8 pad_28E[0x02];          /* 0x28E */
    s32 play_time_frames;      /* 0x290 */
    u8 pad_294[0x26C];         /* 0x294 */
} MainLoopGameWork;

typedef struct {
    u8 pad_00[0xC1];          /* 0x000 */
    u8 pause_lock_flag;       /* 0x0C1 */
    u8 pad_C2[0x36];          /* 0x0C2 */
    s32 frame_flag_f8;        /* 0x0F8 */
    u8 pad_FC[0x64];          /* 0x0FC */
    u8 slot_idx_160;          /* 0x160 */
    s8 slot_flag_161;         /* 0x161 */
    u8 pad_162[0x0E];         /* 0x162 */
    u16 state_flag_170;       /* 0x170 */
    u8 pad_172[0x22];         /* 0x172 */
    s32 aura_timers[4];       /* 0x194 */
    s32 cutscene_stream_flag; /* 0x1A4 */
    u8 pad_1A8[0x14];         /* 0x1A8 */
    u16 overlay_timer;        /* 0x1BC */
    u16 pad_1BE;              /* 0x1BE */
} MainLoopRenderWork;

typedef struct {
    u8 pad_00[0x60];  /* 0x000 */
    s8 clear_60;      /* 0x060 */
    s8 clear_61;      /* 0x061 */
    s8 clear_62;      /* 0x062 */
    s8 clear_63;      /* 0x063 */
    u8 pad_64[0x02];  /* 0x064 */
    s16 clear_66;     /* 0x066 */
    s16 clear_68;     /* 0x068 */
    u8 pad_6A[0x116]; /* 0x06A */
} MainLoopActorSlot;

typedef struct {
    u32 pad_00;         /* 0x00 */
    u8 *primary_base;   /* 0x04 */
    u8 *tail_base;      /* 0x08 */
    u8 *primary_cursor; /* 0x0C */
    u8 *tail_cursor;    /* 0x10 */
    u32 pad_14[3];      /* 0x14 */
    u8 *mid_base;       /* 0x20 */
    u32 pad_24[2];      /* 0x24 */
    s32 voice_slot_id;  /* 0x2C */
} MainLoopMemoryArena;

typedef struct {
    u8 pad_00[0x4B4];   /* 0x000 */
    u8 slot_has_data[2];/* 0x4B4 */
    s16 op_seq;         /* 0x4B6 */
    s32 card_free_kb[2];/* 0x4B8 */
    u8 pad_4C0[0x40];   /* 0x4C0 */
} MainLoopMcSaveWork;

typedef struct {
    f32 vec0[4];     /* 0x00 */
    f32 vec1[4];     /* 0x10 */
    s32 active_flag; /* 0x20 */
    s8 mode_flag;    /* 0x24 */
    u8 pad_25[0x1B]; /* 0x25 */
} MainLoopCameraAnchor;

typedef struct {
    u32 pad_00;       /* 0x00 */
    u16 active_slots; /* 0x04 */
} MainLoopStageControl;

typedef struct {
    s8 indoor_fx_flag; /* 0x00 */
    u8 pad_01[0x1F];   /* 0x01 */
} MainLoopStageMeta;

extern MainLoopStageMeta stage_meta_table[];
extern PadReport pad_report;
extern u16 pad_debug_report_held;
extern sceVu0FMATRIX identity_matrix;
extern sceVu0FMATRIX screen_view_matrix;
extern sceVu0FMATRIX hud_view_matrix;
extern sceVu0FMATRIX view_proj_matrix_a;
extern sceVu0FMATRIX view_proj_matrix_b;
extern u8 stage_model_work[];
extern s8 ring_icon_slot1_flag;
extern s8 item_icon_slot1_flag;
extern struct sceCdlFILE voice_adx_file_info;
extern char mc_prompt_ok_text[];
extern s32 stage_freeze_timer;
extern u8 *memory_stage_pool_base;
extern u8 *memory_sub_pool_ptr;
extern u8 *memory_pool_cursor_base;
extern s32 display_context_state;
extern s32 voice_adx_searched;
extern u8 memory_pool_storage[];

extern MainLoopGameWork game_work_state;
extern MainLoopRenderWork player_render_work;
extern MainLoopActorSlot active_actor_slots[];
extern MainLoopMemoryArena memory_arena_work;
extern MainLoopMemoryArena *memory_arena;
extern MainLoopMcSaveWork mc_save_work;
extern MainLoopCameraAnchor save_camera_anchor;
extern MainLoopStageControl *stage_control;

extern u32 memory_arena_primary_size;
extern u32 memory_arena_mid_size;
extern u32 memory_arena_main_offset;
extern u32 memory_arena_sub_offset;

extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
extern s32 context1_buffer_half;
extern s32 context2_buffer_half;

extern s32 current_stage_id;
extern s32 game_frame_counter;
extern MainLoopSplitWord pad_buttons_held;

extern void __main(void);
extern void Boot_InitHardware(void);
extern void Boot_InitSubsystems(void);
extern s32 CdArchive_UpdateRead(void);
extern void Display_SwapBuffers(void);
extern void FlushCache(s32 mode);
extern void GamePad_Init(void);
extern void McSave_DrawColoredPromptBox(const char *text, s32 text_y, s32 char_count);
extern void Memory_ConfigureArenas(s32 reset_defaults);
extern void Memory_ZeroWords(void *dst, s32 word_count);
extern s32 Movie_PlayEndingStaff(void);
extern s32 Movie_PlayText0(void);
extern void Movie_UnusedStub(void);
extern void Sound_PlayStreamedChunk(s32 table_row);
extern void Sound_StepAndPollBgm(void);
extern void Sprite_DrawFullscreenOverlayBoth(s32 red, s32 green, s32 blue, s32 alpha);
extern void System_ClearWorkBuffers(void);
extern void TextLog_Flush(void);
extern void Texture_PreloadArea(void);
extern void Texture_SendTexFlush(void);
extern void TimeOfDay_Tick(void);
extern void Vu1_UploadMicroprograms(void);

extern void core_w32_d_reset_stage_and_spells(void);
extern void core_w43_i_init_player_render(void);
extern void core_w43_i_reset_camera_vectors(void);
extern void core_w44_b_init_stage_resources(void);
extern void core_w44_d_sync_slot_transforms(void);
extern void game_loop_c_clear_effect_slots(void);
extern void game_loop_d_sync_actor_camera(void);
extern void item_act_f_close_quick_item_bar(void);
extern void item_act_g_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 depth_z, s32 shade, s32 alpha);
extern void item_w29_c_init_stage_model(void *model, u8 *model_buf, s32 anim_slot);
extern void item_w29_c_load_stage_data(void *dst_buf, s32 stage_id);
extern void particle_update_all(void);
extern void shockwave_clear_all(void);
extern void shockwave_update_all(void);
extern void stage_clear_effect_slots(void);
extern void tex_ops_c_run_active_callbacks(void);

extern s32 core_run_pause_menu(s32 mode);
extern s32 core_run_title_menu(s32 skip_intro);
extern void gfx_backup_framebuffer_vram(void);
extern void gfx_restore_framebuffer_vram(void);
extern void gfx_set_gs_test(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
extern void core_step_world_lighting(void);
extern u8 *core_load_stage_package(s32 stage_id, u8 *arena_base);
extern void core_init_stage_entities(s32 stage_id);
extern void core_render_stage_models(s32 stage_id);
extern void core_render_stage_scene(s32 stage_id);
extern void core_update_room_visibility(s32 stage_id);
extern void core_recalc_equipped_ring_flags(void);
extern void core_update_player_input(void);
extern void core_resolve_actor_stage_collisions(void);
extern void core_resolve_actor_stage_collisions_unzoned(void);
extern void core_find_targeted_pickup(void);
extern s32 core_update_pickup_pull_and_collect(void *game_work);
extern void gfx_update_stage_scene_and_input(void);
extern void entity_dispatch_stage_fx(void);
extern void entity_update_prop_drops(void);
extern void item_load_extra_voice(void);
extern void item_load_bgm_bank(void);
extern void item_unload_all_audio(void);
extern void item_ring_craft_menu_init(s32 slot_id, void *tail_base);
extern s32 item_ring_craft_menu_update(void);
extern void item_init_gem_shop_menu(s32 not_ending_stage, void *tail_base);
extern s32 item_step_gem_shop_menu(void);
extern void ui_draw_prompt_box(s32 pos_x, s32 pos_y, s32 color, s32 width, s32 style, s32 alpha);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);
extern void item_hud_update_and_draw(void *game_work);
extern void item_hud_reset_overlays_and_charge(void);
extern s32 item_update_dialog_script(void);
extern void effect_update_all_spells(void);
extern void ui_update_active_actor_slots_and_hp(void);
extern void libdev_recalc_player_elem_stats(void);
extern void libdev_tick_script_vm_slots(void);
extern void ui_mc_save_poll_card_slots(void *mc_work);

int main(void);
void core_step_frame_timers(void);
void core_init_display_and_matrices(void);
void Memory_ResetArenas(void);

#endif
