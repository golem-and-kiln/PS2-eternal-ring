# Eternal Ring — Cold-Boot Bring-Up & Modding Log (`BRINGUP_LOG.md`)

Chronological engineering ledger tracking static recompilation, SDK quarantine, cold-boot blockers, and gameplay upgrades.

---

### [2026-11-23 03:15] Milestone 1 — Vanilla `PS2Recomp` + `PS2_Macro` Baseline Complete
- **Boot ELF:** `SLUS_200.15` (Entry `0x00100008`, `$gp = 0x00360b70`)
- **Static Recomp (`recomp/src/`):** `3,363` function C++ files + `register_functions.cpp` emitted cleanly.
- **Macro Classification (`decomp/symbols.json`):**
  - Studio Engine Functions: **`2,805`** across `8` PS2 subsystems
  - Quarantined Sony SCE SDK: **`454`** (`sceGs*`, `sceSif*`, `sceCd*`, `sceMpeg*`, `sceSd*`)
  - Quarantined Compiler CRT: **`104`**
  - Reconstructed `$a0` Guest-RAM Struct Fields: **`124`** (`decomp/reconstructed_structs.h`)
  - Discovered `$gp` Small-Data Globals: **`3,371`**
- **Next Target:** Build matching `er-decomp/` baseline and `island-of-no-return/` Vulkan/paraLLEl-GS PC port substrate.

### [2026-11-23 03:16] Phase 0 & Phase 1 Complete — CHD Extraction, S0–S2 Intake & Deep Forensics
- **CHD Extraction (`utilities/PS2_CHD/build/chd2iso.exe`):** Extracted `Eternal Ring.iso` (`4,637,687,808` bytes, `2,264,496` sectors, verified Sector 16 `CD001` PVD) from `Eternal Ring.chd` (`665,828,811` bytes, untouched).
- **Disc & Boot ELF (`SLUS_200.15`, USA NTSC-U v1.00):**
  - `SYSTEM.CNF` SHA-1: `f27b56ebffa8dfc18c669493661b172fb488b940`
  - `SLUS_200.15` (`2,485,924` bytes) SHA-1: `6087a8cadb7538a849a4f5760502a39daa6a12af`
  - `er.rom` (`PT_LOAD` `0x00100000`, `2,475,024` bytes) SHA-1: `3bd68188e47f64472ce1253ea02ff188d62e37ef`
  - Entry `0x00100008`, `_gp = 0x00360b70`, `_stack = -1`, `_stack_size = 0x00100000`, `_heap_size = -1`
  - Sections: `.text` (`0x00100000`, `0xF0354`), `.data` (`0x001F0380`, `0x1623F0`), `.vudata` (`0x00352770`, `0x1630`), `.rodata` (`0x00353E00`, `0x4D18`), `.lit4` (`0x00358B80`, `0x2C04`), `.sdata` (`0x0035B800`, `0xC10`), `.sbss` (`0x0035C480`, `0xEC`), `.bss` (`0x0035C580`, `0x181F520`), plus 4 `.DVP.overlay` VU1 microprograms (`0x0`, `0x1000`, `0x2000`, `0x3000`).
  - Embedded Sony SDK versions: `libgraph/libkernl/libdma/libmpeg/libipu/libsdr` `1620`, `libpad` `1630`, `libcdvd/libmc` `1650`, IOP `IOPRP165.IMG` + `FSIOPSND.IRX`.
  - Disc assets (`21` files): `ERDATA.BIN` (`432.8 MB`), `VOICE/VOICEALL.ADX` (`467.7 MB`), `AGETEC.PSS`, `EROPEN.PSS`, `ERDEMO.PSS`, `TEXT0.PSS`, `TEXT1.PSS`, `STAFF.PSS`, `IOP/*.IRX`.
- **Hardware Atlas (`PS2_HARDWARE_ATLAS.json`):** `3,406` functions, `167` dispatch tables, `300` MMIO funcs, `1` hazard.
- **Forensics Report:** Saved to `decomp/docs/er_elf_and_disc_forensics.json`.

### [2026-11-23 03:23] Phase 2 Complete — `er-decomp/` Baseline, Splat Split & Verification Gates
- **Structure:** Created `er-decomp/` mirroring `kfiv-decomp/` (`config/`, `include/macro.inc`, `src/game/{common.h,eeregs.h,ring/,...}`, `src/nonmatching/`, `src/sce/`, `tools/`, `docs/`).
- **Disc & ELF Verification (`tools/extract_elf.py`):** `SLUS_200.15`, `er.rom`, and `SYSTEM.CNF` all verified `OK` against `config/sha1sums.txt`.
- **Splat Disassembly (`tools/split.py`, `splat 0.50.1`):** Split `983 KB` (`0 B` unknown) across `.text`, `.data`, `.vudata`, `.rodata`, `.lit4`, `.sdata`, `.sbss`, `.bss`; `3,610` `.text` labels (`460` named: `_start`, `main`, and `458` verified Sony SDK/CRT routines).
- **TU Live-Range Scan (`tools/tu_scan.py`):** Scanned `2,830` game functions (`0x001000C0..0x001CE130`) -> `1,380` TU groups (`7` multi-function groups covering `1,457` functions, largest `1,326`, `8` must-cut string boundaries).
- **Cross-Match (`tools/match_kfiv_and_sdk.py`):** `414` shared verified SDK/CRT symbols and `53` shared `.rodata` literals with `kfiv-decomp`, plus `19` SIF RPC SIDs (`docs/KFIV_CROSS_MATCH_REPORT.md`).
- **Quality & Syntax Gates (`tools/build_win.py`):** `lint_symbols.py` (`0` findings), `lint_readability.py` (`0` findings), `clang -std=gnu99 -fsyntax-only` on `common.h` and `eeregs.h` (`0` errors). Local git repo initialized and committed cleanly.

## Phase 3 — Native 64-bit Vulkan PC Port (`island-of-no-return/`)

- **Port Scaffold (`island-of-no-return/`):** Clean git root commit `308e5d7` (`1,147` files, `.gitignore` excludes `out/`, `work/`, `data/`, `userdata/`, `decomp/`, retail images). Cloned clean `er-decomp` (`0e10d5c`) into `island-of-no-return/decomp/`.
- **Third-Party & PS2 Math:** Vendored `cjson`, `imgui`, `ico-audio`, `parallel-gs` (+ 8 idempotent Granite patches verified clean after re-configure), and Newlib `libm` under `port/sdk/newlib_libm/` (`ps2_libm` excluding `ef_sqrt.c`, `wf_sqrt.c`, `w_sqrt.c`, wrapping `sf_atan.c` via `ps2_atanf_newlib`).
- **Decoupling & Bootstrap:** Removed 21 King's Field IV-only files (`automap`, `quicksave`, `teleport`, `cheats`, `weapon_sets`, `stats`, `game_dump`), rewired `port/` hooks to `er_game_*`, `ER_DISC`, `ER_DATA_DIR`, and `PORT_VU1_INTERP`, adapted `port/platform/disc.c` for `\SYSTEM.CNF` + `\SLUS_200.15` + `\ERDATA.BIN`, and added [`game/er_bootstrap.c`](../island-of-no-return/game/er_bootstrap.c).
- **Build & Verification (`windows-clang` + `Ninja` + WinLibs Clang `19.1.1`):**
  - Built `er.exe`, `er-gsreplay.exe`, `er-sampler.exe`, and all test binaries cleanly.
  - `ctest --test-dir out/windows-clang --output-on-failure`: `31/31` (`100%`) passed in `42.49 sec`.
  - `er.exe --disc "..\Eternal Ring.iso" --step0-check`: exit `0` — `[er-step0] PASS SLUS_200.15=2485924 (lsn=1100001) IOPRP165.IMG=98901 ERDATA.BIN=432832512 (lsn=1101404, toc_nonempty=275) VOICEALL.ADX=467734528`.

## Phase 4 — Hub Registration, `backups/`, & Codex (`470_eternal_ring`)

- Created `games/Eternal Ring/backups/` mirroring `games/King's Field 4/backups/`.
- Updated `PlayStation 2/GAME_ROSTER.md` row `#2` (`Eternal Ring`) and `PlayStation 2/PS2_MANIFEST.json` (`eternal_ring` entry).
- Updated `PS2_Observer` telemetry state (`--game "Eternal Ring" --state-only`).
- Authored Dewey `470` Codex docs (`470_ETERNAL_RING_MASTER_INDEX.md` + `books/472_COMPENDIUM_ETERNAL_RING_ELF_DISC_AND_ENGINE.md`).

## Phase 5 — Live Recomp-to-Holyland Bridge & `island-of-no-return` PC Port (`0a5c6ba`)

- Implemented the `island-of-no-return/game/recomp_bridge/` bridge (`ps2_runtime.h`, `bridge_runtime.cpp`, `bridge_stubs.cpp`, `bridge_syscalls.cpp`, `er_recomp_main.cpp`, and runtime support headers) plus `tools/gen_recomp_unity.py`, `CMakeLists.txt`, and `port/platform/{dmac.c,ee_address.c,kernel.c}` updates (committed in `island-of-no-return` at `0a5c6ba`; `island-of-no-return/decomp` clean at `0e10d5c`).
- Key live execution fixes:
  - Per-EE-thread active context (`m_threadCtx[64]` indexed by `::GetThreadId()`) in `PS2Runtime::runLoop` / `PS2Runtime::activeContext()`.
  - `syncMpegToGuest` writes `mp->sys` at guest `+0x40u` (`sysGuest = slot.cbScratchGuest + 0x80u`, with `sceMpegIsEnd` at `+0` and `!sceMpegIsRefBuffEmpty` at `+4` for `sub_001DBC30`/`sub_001DBC40`), plus `::sceMpegDelete(&slot->hostMp)` slot reuse cleanup and `er_bridge::deleteMpegByGuestAddr`.
  - Forwarded the 5th argument in `ps2_stubs::sceSdRemote` when `argc == 4 && (args[1] & 3u) == 3u` (`args[4] = getArgU32(ctx, rdram, 6)`), and installed `g_ps2RecompiledFunctionTable` overrides for `0x001D3378u` (`sceSifFreeIopHeap`) and `0x001DBAD8u` (`sceMpegDelete`).
- Verified live gameplay & audio on `out/windows-clang/er.exe`:
  - `ctest --test-dir out/windows-clang --output-on-failure`: `31/31` passed (`43.43 s`).
  - `--step0-check`: PASS (`SLUS_200.15=2485924`, `IOPRP165.IMG=98901`, `ERDATA.BIN=432832512`, `toc_nonempty=275`, `VOICEALL.ADX=467734528`).
  - Live boot through FMVs (`AGETEC.PSS`, `EROPEN.PSS`, `TEXT0.PSS`), `ETERNAL RING` Title Screen, `FROM SOFTWARE` logo, `Load Data` UI, and real-time 3D `NEWGAME` opening ship cutscene on both `--renderer gs` (`2800` frames, `2541` drawn whole frames, `VU1 15.546 s: 3300533 runs, 1658608318 instructions`) and `--renderer pc` (`2700` frames, `97458623` primitives / `97485871` triangles in `365089` batches, `2679` passes).
  - 48 kHz WAV audio dump (`--frames 1200`): `960960` frames (`1921920` samples), `734269` nonzero samples, `max_abs=32766`; live windowed `--presenter vulkan` runs exited `0` for both `--renderer gs` and `--renderer pc`.
- Configured `island-of-no-return/run_eternal_ring.bat` and root shortcut `<path/to/island-of-no-return - Eternal Ring.lnk>` (defaults to `--renderer gs`).

## Phase 6 — KF4 PC Port Standards Parity, Mouse Menu Navigation, Cross-Game Boilerplate, & Vanilla Delta Snapshot (`4661c1e`)

- Created reusable boilerplate in `PlayStation 2/port_standards/` (`PORT_STANDARDS_PLAYBOOK.md`, `make_vanilla_backup_and_delta.py`, `ps2_recomp_pc_hooks.h`, `audit_port_standards.py`).
- Snapshotted vanilla baseline before modifying the port (`games/Eternal Ring/backups/vanilla_baseline/` with tags `vanilla-baseline` at `0e10d5c` and `vanilla-pc-port-baseline` at `0a5c6ba` + git bundles + `VANILLA_MANIFEST.json`).
- Upgraded `island-of-no-return/port/` to full `King's Field 4` (`holyland`) Settings/Rendering/Controls parity (`4661c1e`):
  - **Display & Graphics Settings (`F1`):** Borderless monitor resolution (`Window size {0, 0}`), Full screen, Widescreen (16:9), live FOV slider (`70`–`120` deg with `100` / `80` presets), Picture shape, Scaling (`Best` cubic + `Sharpen`), Frame rate / Sync, Resolution (`Auto`, `1x`–`4x`), MSAA (`Off`–`8x`), Texture quality (`Anisotropic 16x`), Draw distance (`1x`–`Max`), Sky mode, Ray-traced shadows (`pcr_rt.cpp`), and Debug `F8`.
  - **Mouse Menu Navigation:** Added `cursor_tex.h` custom menu cursor outside 3D gameplay (`menu_cursor_visible()`), full ImGui Settings mouse support, and `port/sdk/controls.c` wheel/horizontal-wheel (`wheel_x`), mouse `X1`/`X2` left/right, and configurable left/right/middle click bindings outside play.
  - **Live Engine Hooks:** Wired `sceVu0ViewScreenMatrix` (`0x001D7B18u`) via `game/recomp_bridge/ps2_recomp_pc_hooks.h` + `er_recomp_main.cpp` + `bridge_stubs.cpp::sceGsSyncV`, plus universal PC renderer fog scaling in `pcr_canvas.cpp` (`pcr_set_draw_distance` / `pcr_draw_distance_mode`).
  - Updated `run_eternal_ring.bat` and `<path/to/island-of-no-return - Eternal Ring.lnk>` to default to `--renderer pc`.
- Verified (`4661c1e`):
  - Full CMake build (`er.exe`, `er-gsreplay.exe`, `pcr_gif_test`, `pcr_textures_test`, `gsn_vram_test`) -> exit `0`.
  - `ctest` `31/31` (`43.21 sec`, exit `0`), `--step0-check` with `--disc` and auto-disc (exit `0`), `audit_port_standards.py` (`ALL PASS`).
  - Live `ER_OVERLAY_SHOT=display@120,graphics@140,controls@160` (`2560x1440` PNGs verified), live 2,700-frame enhanced `--renderer pc --widescreen --fov 100 --native-scale 2 --native-msaa 4 --native-aniso 16 --present-sharpen 1.0 --draw-distance 2` (`1280x896` PNGs verified), and `--renderer gs` Vulkan check (`exit 0`).
  - Emitted delta patches in `games/Eternal Ring/backups/deltas/` (`island-of-no-return_delta_from_vanilla.patch`, `er-decomp_delta_from_vanilla.patch`, `DELTA_SUMMARY.md`).
