# PS2 Project — Eternal Ring (`SLUS-20015`)

- **Engine:** FromSoftware Early PS2 RPG Engine
- **Developer / Publisher:** FromSoftware / Agetec (2000)
- **Regional Build:** `Eternal Ring (NTSC-U)` (`NTSC`, Version `1.00`)
- **Boot ELF:** [`../../recomp/disc/SLUS_200.15`](../../recomp/disc/SLUS_200.15) (`2,485,924` bytes | SHA-256: `fd87861406402f113329a2b05d267528b8d51f48c20024239cf6d5b91c8e4a6d`)
- **MIPS R5900 Entry / `$gp`:** Entry `0x00100008` | `$gp = 0x00360b70` *(via .reginfo (ri_gp_value))*
- **Estimated Function Count:** `~2,465` MIPS functions
- **Vanilla Static Recomp (`recomp/src/`):** `3,366` generated C++/H files via `PS2Recomp`

---

## Folder Contract (`Vanilla` vs `Modded`)

| Folder | Role | Contents |
| :--- | :--- | :--- |
| **[`../../recomp/`](../../recomp/)** | **Vanilla Baseline** *(Do Not Hand-Edit `src/`)* | `disc/` (Boot ELF, `SYSTEM.CNF`, `.IRX` modules), `config.toml`, and untouched `ps2_recomp` C++ output in `src/` |
| **[`../`](../)** (`decomp/`) | **Modded / Decompiled** *(Active Workspace)* | `src/` (upgraded/decompiled C++ functions & overrides) + `docs/` (`ELF_ANATOMY_REPORT.md`, technical notes, structs) |
