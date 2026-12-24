<div align="center">
  <h1>Eternal Ring (PS2)</h1>
  <p>
    <img src=".github/badges/badge-decomp.svg" alt="Decomp Status" />
    <img src=".github/badges/badge-pc-port.svg" alt="PC Port Status" />
    <br />
    <img src=".github/badges/badge-playable.svg" alt="Playable" />
    <img src=".github/badges/badge-finished.svg" alt="Finished" />
  </p>
  <p>Vibe coded by <a href="https://github.com/sheeshfr"><b>SheeshFr</b></a></p>
  <p><a href="https://github.com/Golem-and-Kiln/golem"><img src="https://raw.githubusercontent.com/Golem-and-Kiln/golem/main/src/Assets/golem-logo.png" alt="Golem Logo" width="80" /></a></p>
  <p><a href="https://github.com/Golem-and-Kiln/golem"><b>Play it on Golem</b></a></p>
</div>

> [!IMPORTANT]
> **Not a Vanilla Recomp:** This is a **heavily modded PC port** built to the personal standards of [SheeshFr](https://github.com/sheeshfr), the author of all these projects. **Do not come looking for a vanilla experience.** If this game doesn't have a vanilla recomp yet and you want one, I am not going to make a vanilla PC port for you — use **[Kiln](https://github.com/Golem-and-Kiln/kiln)** to make it yourself.

---

## Kiln Decomp Progress

- 938 files totaling 81,906 lines of code
- 2,829 functions with 3,609 symbols named
- 1,723 structs, 7,610 fields, 1,159 globals

| Folder | Files | Purpose |
|---|---:|---|
| [kiln_decomp/src/game/collision/](kiln_decomp/src/game/collision/) | 76 | Stage and actor collision resolution and boundary checks |
| [kiln_decomp/src/game/core/](kiln_decomp/src/game/core/) | 111 | Main loop, core engine tasks, draw slots, and overlays |
| [kiln_decomp/src/game/debug/](kiln_decomp/src/game/debug/) | 4 | Debug text log font loading and character output |
| [kiln_decomp/src/game/effect/](kiln_decomp/src/game/effect/) | 165 | Spell projectiles, elemental bursts, impacts, and visual effects |
| [kiln_decomp/src/game/enemy/](kiln_decomp/src/game/enemy/) | 87 | Enemy behavior routines, transitions, and combat state |
| [kiln_decomp/src/game/entity/](kiln_decomp/src/game/entity/) | 126 | Entity controllers, boss flags, and animated texture helpers |
| [kiln_decomp/src/game/gfx/](kiln_decomp/src/game/gfx/) | 100 | Sky backdrops, fog layers, GS DMA queues, and rendering setup |
| [kiln_decomp/src/game/input/](kiln_decomp/src/game/input/) | 6 | Controller polling, pad remapping, and input state |
| [kiln_decomp/src/game/item/](kiln_decomp/src/game/item/) | 98 | Item tiers, labels, inventory tables, and item window UI |
| [kiln_decomp/src/game/libdev/](kiln_decomp/src/game/libdev/) | 15 | Hardware helpers, actor range updates, and stat recalculation |
| [kiln_decomp/src/game/map/](kiln_decomp/src/game/map/) | 155 | Area layouts, map entity behaviors, and world streaming |
| [kiln_decomp/src/game/map_object/](kiln_decomp/src/game/map_object/) | 27 | Interactive world objects, doors, and spatial props |
| [kiln_decomp/src/game/math/](kiln_decomp/src/game/math/) | 7 | Vector distance, matrix math, and spatial query helpers |
| [kiln_decomp/src/game/model/](kiln_decomp/src/game/model/) | 41 | Actor model handlers, skeletal animation, and idle states |
| [kiln_decomp/src/game/player/](kiln_decomp/src/game/player/) | 94 | Player state machine, movement physics, and spell casting |
| [kiln_decomp/src/game/ring/](kiln_decomp/src/game/ring/) | 128 | Magic Ring forging, aura states, and spell activation |
| [kiln_decomp/src/game/save/](kiln_decomp/src/game/save/) | 48 | Memory card serialization and save state operations |
| [kiln_decomp/src/game/script/](kiln_decomp/src/game/script/) | 19 | Event script opcodes, waits, and asynchronous task dispatch |
| [kiln_decomp/src/game/sound/](kiln_decomp/src/game/sound/) | 17 | SPU2 sound driver bindings and voice channel management |
| [kiln_decomp/src/game/ui/](kiln_decomp/src/game/ui/) | 80 | HUD gauges, menu auras, dialogs, and screen transitions |

## Legal & Clean-Room Notice

This repository contains **no copyrighted game assets, retail ROMs/ISOs, retail binaries, raw disassembly, static recompilation output, or console SDK files**. Supply your own lawfully dumped copy locally to build or play.