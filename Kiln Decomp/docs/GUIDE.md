# Eternal Ring — Explorer's Guide

A plain-English map of the **Eternal Ring** semantic C99 codebase for researchers, modders, and contributors.

## Quick Stats

- 938 files totaling 82,421 lines of code
- 2,829 functions with 3,609 symbols named
- 1,724 structs, 7,611 fields, 1,159 globals

## Where to Find Things (`src/game/`)

| Subsystem | Files | What It Controls | Example Entry Points |
|---|---:|---|---|
| [`collision/`](../src/game/collision/) | 53 | Collision subsystem routines and state | `collision_act_a_wing_flap_update`, `collision_act_a_free_voice`, `collision_act_a_alloc_voice` |
| [`core/`](../src/game/core/) | 62 | Core engine tasks, draw slots, overlays, and mesh submission | `core_resolve_actor_stage_collisions_unzoned`, `core_step_actor_up`, `core_step_actor_down` |
| [`debug/`](../src/game/debug/) | 2 | Debug subsystem routines and state | `TextLog_LoadFont`, `TextLog_SetWindow`, `TextLog_PutChar` |
| [`effect/`](../src/game/effect/) | 109 | Effect subsystem routines and state | `effect_vortex_burst_spell_update`, `effect_arc_spell_fly_update`, `effect_arc_spell_impact_update` |
| [`enemy/`](../src/game/enemy/) | 62 | Enemy subsystem routines and state | `enemy_act_a_init_fall_fade`, `enemy_act_a_update_fall_fade`, `enemy_act_a_init_scale_pulse` |
| [`entity/`](../src/game/entity/) | 89 | Entity subsystem routines and state | `entity_act_a_set_boss_flag`, `entity_act_a_scroll_tex_and_shift_vram`, `entity_act_a_shift_vram_large` |
| [`gfx/`](../src/game/gfx/) | 65 | Gfx subsystem routines and state | `Backdrop_DrawSkyQuad`, `Backdrop_DrawHorizonBand`, `Backdrop_DrawDepthFogLayers` |
| [`input/`](../src/game/input/) | 3 | Controller polling, pad remapping, and input state | `Pad_Init`, `Pad_OpenPort`, `Pad_Update` |
| [`item/`](../src/game/item/) | 62 | Item subsystem routines and state | `item_act_a_get_item_tier`, `item_act_a_draw_window_title`, `item_act_a_draw_category_label` |
| [`libdev/`](../src/game/libdev/) | 10 | Libdev subsystem routines and state | `libdev_update_all_actor_ranges`, `libdev_init_player_stats`, `libdev_recalc_player_elem_stats` |
| [`map/`](../src/game/map/) | 112 | Map subsystem routines and state | `map_beholder_update_eye`, `map_beholder_on_hit`, `map_beholder_on_extra` |
| [`map_object/`](../src/game/map_object/) | 20 | Map_object subsystem routines and state | `mapobj_act_a_spawn_burst`, `mapobj_act_a_steer_toward`, `mapobj_act_a_offset_orbit_pos` |
| [`math/`](../src/game/math/) | 3 | Vector, matrix, interpolation, and VU0 math helpers | `math_find_nearest_actor`, `math_edit_debug_fog_and_clear`, `Vec_Distance3D` |
| [`model/`](../src/game/model/) | 28 | Model subsystem routines and state | `model_act_a_init_handlers`, `model_act_a_idle_anim`, `model_act_a_patrol_turn` |
| [`player/`](../src/game/player/) | 63 | Player state machine, actions, and movement physics | `player_spell_track_update`, `player_spell_rotate_dir_a`, `player_spell_orb_init` |
| [`ring/`](../src/game/ring/) | 87 | Ring subsystem routines and state | `ring_act_aura_init`, `ring_act_aura_hold`, `ring_act_aura_noop` |
| [`save/`](../src/game/save/) | 33 | Save state serialization and memory card integration | `save_op_set_camera_look_target`, `save_op_bind_extra_model_cam`, `save_op_wait_sync_mode_a` |
| [`script/`](../src/game/script/) | 14 | Event scripts, stage triggers, and object state controllers | `script_op_nop`, `script_op_wait`, `script_op_run_async_task` |
| [`sound/`](../src/game/sound/) | 9 | Sound subsystem routines and state | `SoundDriver_Init`, `SoundDriver_ReleaseAll`, `SoundDriver_Remote` |
| [`ui/`](../src/game/ui/) | 52 | HUD elements, text rendering, and screen transitions | `ui_release_aura_update`, `ui_target_aura_init`, `ui_target_aura_update` |

## Repository Layout Explained

- **`src/game/`** — The readable C99 game code, organized by subsystem folder. Every file is standard C99 with named functions, structs, and fields.
- **`include/`** — Header files (`*.h`) defining recovered game structs, constants, and function prototypes, mirroring `src/game/`.
- **`config/symbol_addrs.txt`** — Master address-to-name map (`Symbol = 0xADDR;`) for every function and global variable. Ideal for importing into Ghidra or Binary Ninja.
- **`bridge/`** — Auto-generated ABI glue (`semantic_bridge.c` / `.h`) that connects these C99 functions to a local static recompiler. You do **not** need to read or edit these files to understand the game.
- **`docs/`** — Progress telemetry (`progress/`), hardware/memory documentation, and this guide.

## Browsing & Local Syntax Check

- **Search a function or global address:** look up any name in `config/symbol_addrs.txt` (or `config/functions_catalog.json`).
- **Compile-check any C file locally** (requires Clang):

```sh
clang -std=gnu99 -fsyntax-only -Wall -Wextra -Werror -Iinclude -Isrc/game src/game/<subsystem>/<file>.c
```

