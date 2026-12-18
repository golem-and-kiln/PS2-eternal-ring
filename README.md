<div align="center">
  <h1>Eternal Ring (PS2)</h1>
  <h3>Kiln Decomp &amp; Golem PC Port</h3>
  <p>
    <img src=".github/badges/badge-decomp.svg" alt="Decomp Status" />
    <img src=".github/badges/badge-pc-port.svg" alt="PC Port Status" />
    <br />
    <img src=".github/badges/badge-playable.svg" alt="Playable" />
    <img src=".github/badges/badge-finished.svg" alt="Finished" />
  </p>
  <p>Vibe coded by <a href="https://github.com/sheeshfr"><b>SheeshFr</b></a></p>
  <p><a href="https://github.com/Golem-and-Kiln/golem"><img src="https://raw.githubusercontent.com/Golem-and-Kiln/golem/main/src/Assets/golem-logo.png" alt="Golem Logo" width="80" /></a></p>
  <p><a href="https://github.com/Golem-and-Kiln/golem"><b>Play it via Golem NOW!</b></a></p>
</div>

> [!IMPORTANT]
> **Not a Vanilla Recomp:** This is a **heavily modded PC port** built to the personal standards of [SheeshFr](https://github.com/sheeshfr), the author of all these projects. **Do not come looking for a vanilla experience.** If this game doesn't have a vanilla recomp yet and you want one, I am not going to make a vanilla PC port for you — use **[Kiln](https://github.com/Golem-and-Kiln/kiln)** to make it yourself.

---

> **Start Here:** New to the decompilation? Read the **[Explorer's Guide (Kiln Decomp/docs/GUIDE.md)](Kiln%20Decomp/docs/GUIDE.md)** to jump straight to gameplay, combat, menu, audio, or save code.

## Kiln Decomp Progress

- 938 files totaling 82,421 lines of code
- 2,829 functions with 3,609 symbols named
- 1,724 structs, 7,611 fields, 1,159 globals

| Folder | Files | Purpose |
|---|---:|---|
| [Kiln Decomp/src/game/collision/](Kiln%20Decomp/src/game/collision/) | 53 | Stage and actor collision resolution and boundary checks |
| [Kiln Decomp/src/game/core/](Kiln%20Decomp/src/game/core/) | 62 | Main loop, core engine tasks, draw slots, and overlays |
| [Kiln Decomp/src/game/debug/](Kiln%20Decomp/src/game/debug/) | 2 | Debug text log font loading and character output |
| [Kiln Decomp/src/game/effect/](Kiln%20Decomp/src/game/effect/) | 109 | Spell projectiles, elemental bursts, impacts, and visual effects |
| [Kiln Decomp/src/game/enemy/](Kiln%20Decomp/src/game/enemy/) | 62 | Enemy behavior routines, transitions, and combat state |
| [Kiln Decomp/src/game/entity/](Kiln%20Decomp/src/game/entity/) | 89 | Entity controllers, boss flags, and animated texture helpers |
| [Kiln Decomp/src/game/gfx/](Kiln%20Decomp/src/game/gfx/) | 65 | Sky backdrops, fog layers, GS DMA queues, and rendering setup |
| [Kiln Decomp/src/game/input/](Kiln%20Decomp/src/game/input/) | 3 | Controller polling, pad remapping, and input state |
| [Kiln Decomp/src/game/item/](Kiln%20Decomp/src/game/item/) | 62 | Item tiers, labels, inventory tables, and item window UI |
| [Kiln Decomp/src/game/libdev/](Kiln%20Decomp/src/game/libdev/) | 10 | Hardware helpers, actor range updates, and stat recalculation |
| [Kiln Decomp/src/game/map/](Kiln%20Decomp/src/game/map/) | 112 | Area layouts, map entity behaviors, and world streaming |
| [Kiln Decomp/src/game/map_object/](Kiln%20Decomp/src/game/map_object/) | 20 | Interactive world objects, doors, and spatial props |
| [Kiln Decomp/src/game/math/](Kiln%20Decomp/src/game/math/) | 3 | Vector distance, matrix math, and spatial query helpers |
| [Kiln Decomp/src/game/model/](Kiln%20Decomp/src/game/model/) | 28 | Actor model handlers, skeletal animation, and idle states |
| [Kiln Decomp/src/game/player/](Kiln%20Decomp/src/game/player/) | 63 | Player state machine, movement physics, and spell casting |
| [Kiln Decomp/src/game/ring/](Kiln%20Decomp/src/game/ring/) | 87 | Magic Ring forging, aura states, and spell activation |
| [Kiln Decomp/src/game/save/](Kiln%20Decomp/src/game/save/) | 33 | Memory card serialization and save state operations |
| [Kiln Decomp/src/game/script/](Kiln%20Decomp/src/game/script/) | 14 | Event script opcodes, waits, and asynchronous task dispatch |
| [Kiln Decomp/src/game/sound/](Kiln%20Decomp/src/game/sound/) | 9 | SPU2 sound driver bindings and voice channel management |
| [Kiln Decomp/src/game/ui/](Kiln%20Decomp/src/game/ui/) | 52 | HUD gauges, menu auras, dialogs, and screen transitions |

## Legal & Clean-Room Notice

This repository contains **no copyrighted game assets, retail ROMs/ISOs, retail binaries, raw disassembly, static recompilation output, or console SDK files**. Supply your own lawfully dumped copy locally to build or play.