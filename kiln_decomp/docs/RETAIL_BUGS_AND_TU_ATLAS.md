# Eternal Ring — Translation-Unit Boundaries, Readability Scorecard & Retail Bug Atlas

- **Target Boot ELF:** `SLUS_200.15` (`_gp = 0x00360b70`)
- **Studio Functions Scanned:** `2985`
- **Recovered Translation-Unit Groups (`tu_scan`):** `2283` (`21` multi-function TUs covering `723` functions; largest TU `189` functions)
- **Duplicate-String Mandatory Cut Boundaries (`must_cut`):** `8`
- **Relocation-Masked Sony SDK Signatures Indexed (`lib_layout`):** `0` (`utilities/PS2_Macro/sce_sdk22_masked_signatures.json`)
- **Cross-TU ABI Prototype Mismatches (`port_abi_check`):** `0`
- **Original FromSoftware Retail Bugs Mapped to PAL (`SLES_509.20`):** `0`

## 1. Readability & Anti-Machine-Output Scorecard (`readability_scan`)

| Metric | Active `decomp/` Override Tree | Reference `kfiv-decomp` (`SLUS_203.18`) |
|---|---|---|
| Files Scanned | `5` | `-` |
| Structs Recovered (No `unkXX`) | `9 / 9 (100.00%)` | `-` |
| Struct Fields Named | `127 / 127 (100.00%)` | `-` |
| Unused Padding Fields (`padXX`) | `27` | `-` |
| Struct Field Accesses Named | `9 / 9 (100.00%)` | `-` |
| Bitmask Operations Named | `0 / 0 (100.00%)` | `-` |
| Raw Pointer Offset Casts Left | `0` | `-` |
| `goto` Statements Left | `0` | `-` |
| `// match:` Byte-Matching Notes | `0` | `-` |

## 1B. Readability Filter Rule Breakdown (`lint_readability` 15-Rule Gate)

| Rule ID | Target Pattern Rejected | Active `decomp/` Findings | Reference `kfiv-decomp` Findings |
|---|---|---:|---:|
| `m2c-name` | `arg0`, `temp_a0`, `var_v0`, `phi_s1`, `sp10`, `saved_reg_*` | `0` | `-` |
| `raw-type` | `unsigned`, `signed char`, `short`, `long` instead of `u8..u64`/`s8..s64` | `0` | `-` |
| `short-name` | 1–2 char locals/params (`s`, `v`, `p`) or generic (`tmp`, `val`, `ret`, `ptr`) | `0` | `-` |
| `hex-name` | Offset-style names (`f1B4`, `s44`, `p0C`) instead of `unkXX` | `0` | `-` |
| `match-artifact` | Permuter leftovers (`new_var*`, `dummy*`) | `0` | `-` |
| `local-struct` | `struct`/`typedef struct` defined inside `.c`/`.cpp` instead of `.h` | `0` | `-` |
| `generic-type` | Generic type names (`Obj`, `Ctl`, `Actor`, `Data`, `State`, `Work`) | `0` | `-` |
| `offset-cast` | Raw byte-offset casts (`*(T *)((char *)p + 0x10)`) | `0` | `-` |
| `hw-define` | Local `#define` for EE MMIO (`0x1xxxxxxx`) instead of shared header | `0` | `-` |
| `compound-assign` | Expanded `x = x + y;` instead of `x += y;` | `0` | `-` |
| `pasted-types` | Pasted `decomp.me` typedefs or `#define NULL`/`TRUE`/`FALSE` | `0` | `-` |
| `inline-address` | Hardcoded raw EE/SPR pointers (`0x7000xxxx`, `(T *)0x1xxxxxxx`) | `0` | `-` |
| `proto-conflict` | Cross-TU declaration vs. definition signature mismatches | `0` | `-` |
| `raw-case-label` | Raw numeric `case N:` labels instead of named enum constants | `0` | `-` |
| `unnamed-bitmask` | Raw hex bitmasks (`& 0x40000`) instead of `UPPER_CASE` flags | `0` | `-` |
| **Total (15 Rules)** | **5 / 5 clean files** | **`0`** | **`-`** |

## 2. Largest Recovered Original `.c` Translation Units (`tu_scan` Live-Range Solver)

| Start VA | End VA | Functions | First Function | Last Function | Primary Tying Evidence |
|---|---|---:|---|---|---|
| `0x001bcda0` | `0x001c4240` | `189` | `sub_001BCDA0` | `sub_001C4118` | static 0x0035c54c (.sbss) shared by sub_001BCDA0..sub_001BD258 |
| `0x001653e0` | `0x00175d38` | `112` | `sub_001653E0` | `sub_00175BC0` | static 0x0035c500 (.sbss) shared by sub_001653E0..sub_00166410 |
| `0x00100008` | `0x0010e350` | `82` | `sub_00100008` | `sub_0010E028` | static 0x0035c480 (.sbss) shared by sub_00100008..sub_0010E028 |
| `0x001d0c88` | `0x001d9a58` | `67` | `sub_001D0C88` | `sub_001D98D8` | .bss address order: 0x01b73ec0 used before 0x01b6fff0 finishes |
| `0x00125330` | `0x0012a1a0` | `46` | `sub_00125330` | `sub_00129C70` | static 0x01ade260 (.bss) shared by sub_00125330..sub_00129C70 |
| `0x0018da18` | `0x00192ab0` | `42` | `sub_0018DA18` | `sub_001929F0` | static 0x00440000 (.bss) shared by sub_0018DA18..sub_001929F0 |
| `0x00198158` | `0x0019b610` | `34` | `sub_00198158` | `sub_0019B270` | static 0x00370000 (.bss) shared by sub_00198158..sub_0019B270 |
| `0x001cb528` | `0x001ce130` | `29` | `sub_001CB528` | `sub_001CE0D8` | static 0x0035c554 (.sbss) shared by sub_001CB528..sub_001CE0D8 |
| `0x001636a0` | `0x00164760` | `17` | `sub_001636A0` | `sub_00164728` | static 0x0035c4a8 (.sbss) shared by sub_001636A0..sub_00164728 |
| `0x001772d0` | `0x0017a0d0` | `16` | `sub_001772D0` | `sub_00179B30` | static 0x0035c544 (.sbss) shared by sub_001772D0..sub_00178C60 |
| `0x001e6610` | `0x001e8a58` | `15` | `sub_001E6610` | `sub_001E88F0` | static 0x01b7b8c0 (.bss) shared by sub_001E6610..sub_001E88F0 |
| `0x001649a0` | `0x001652e8` | `14` | `sub_001649A0` | `sub_00165280` | static 0x0035c4c0 (.sbss) shared by sub_001649A0..sub_00164CA0 |
| `0x001ea300` | `0x001eb818` | `12` | `sub_001EA300` | `sub_001EA9F8` | .rodata address order: 0x003587e0 used before 0x00358740 finishes |
| `0x0011e488` | `0x00122988` | `10` | `sub_0011E488` | `sub_001220A0` | static 0x01adde60 (.bss) shared by sub_0011E488..sub_001220A0 |
| `0x001efb38` | `0x001f00e8` | `10` | `sub_001EFB38` | `sub_001F0088` | static 0x0035c568 (.sbss) shared by sub_001EFB38..sub_001F0088 |
| `0x001caa58` | `0x001cb528` | `8` | `sub_001CAA58` | `sub_001CB500` | static 0x01b72600 (.bss) shared by sub_001CAA58..sub_001CB500 |
| `0x001c4240` | `0x001c46c8` | `7` | `sub_001C4240` | `sub_001C4668` | string 0x003567a8 (.rodata) shared by sub_001C4240..sub_001C4390 |
| `0x001ca0c0` | `0x001ca8d8` | `5` | `sub_001CA0C0` | `sub_001CA6E8` | .bss address order: 0x01b31d00 used before 0x01b2fff0 finishes |
| `0x00157c58` | `0x00157f38` | `3` | `sub_00157C58` | `sub_00157E40` | string 0x0035c1b8 (.sdata) shared by sub_00157C58..sub_00157E40 |
| `0x001766e0` | `0x00176810` | `3` | `sub_001766E0` | `sub_00176738` | static 0x01aded90 (.bss) shared by sub_001766E0..sub_00176738 |

## 3. Original FromSoftware Retail Bugs Mapped to PAL (`SLES_509.20` <-> `SLUS_203.18`)

| Bug Title (`RETAIL_BUGS.md`) | PAL VA (`SLES_509.20`) | US VA (`SLUS_203.18`) | Function / Source | Runtime Effect |
|---|---|---|---|---|
