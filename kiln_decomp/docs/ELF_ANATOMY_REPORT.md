# PS2 MIPS R5900 ELF Anatomy Report — `SLUS_200.15`

- **SHA-256:** `fd87861406402f113329a2b05d267528b8d51f48c20024239cf6d5b91c8e4a6d`
- **File Size:** `2,485,924` bytes
- **Entry Point (`e_entry`):** `0x00100008`
- **Global Pointer (`$gp`):** `0x00360b70` *(via .reginfo (ri_gp_value))*
- **ELF Flags (`e_flags`):** `0x20924001`
- **Embedded Symbol Table:** `Stripped retail ELF`
- **Fast MIPS Stack-Prologue Count (`addiu $sp, $sp, -N`):** `~2,465` functions

## 1. Loadable Program Segments (`PT_LOAD`)

| # | Virtual Address | File Offset | File Size | Mem Size | Perms |
| :---: | :---: | :---: | ---: | ---: | :---: |
| 0 | `0x00100000` | `0x00001000` | `2,475,024` | `27,769,504` | `RWX` |

## 2. ELF Section Headers

| # | Name | Virtual Address | File Offset | Size (Bytes) |
| :---: | :--- | :---: | :---: | ---: |
| 1 | `.text` | `0x00100000` | `0x00001000` | `983,892` |
| 2 | `.vutext` | `0x001f0354` | `0x000f1354` | `0` |
| 3 | `.reginfo` | `0x001f0354` | `0x0025d494` | `24` |
| 4 | `.data` | `0x001f0380` | `0x000f1380` | `1,450,992` |
| 5 | `.vudata` | `0x00352770` | `0x00253770` | `5,680` |
| 6 | `.rodata` | `0x00353e00` | `0x00254e00` | `19,736` |
| 7 | `.lit4` | `0x00358b80` | `0x00259b80` | `11,268` |
| 8 | `.sdata` | `0x0035b800` | `0x0025c800` | `3,088` |
| 9 | `.sbss` | `0x0035c480` | `0x0025d480` | `236` |
| 10 | `.bss` | `0x0035c580` | `0x0025d494` | `25,294,112` |
| 11 | `.vubss` | `0x01b7baa0` | `0x0025d494` | `0` |
| 12 | `.DVP.ovlytab` | `0x01b7baa0` | `0x0025d4ac` | `48` |
| 13 | `.DVP.ovlystrtab` | `0x01b7baa0` | `0x0025d4dc` | `130` |
| 14 | `.DVP.overlay..0x2000.625463.19.0` | `0x00000000` | `0x0025d55e` | `1,760` |
| 15 | `.DVP.overlay..0x1000.625463.38.1` | `0x00000000` | `0x0025dc3e` | `1,336` |
| 16 | `.DVP.overlay..0x0.625463.59.2` | `0x00000000` | `0x0025e176` | `1,184` |
| 17 | `.DVP.overlay..0x3000.625463.83.3` | `0x00000000` | `0x0025e616` | `1,168` |
| 18 | `.shstrtab` | `0x00000000` | `0x0025eaa6` | `261` |

## 3. Detected Sony EE SDK & Middleware Quarantine Markers

`_start`, `printf`, `sceCd`, `sceGs`, `sceMpeg`, `sceSif`

## 4. Sample Disc & Asset Reference Strings

- `cdrom0:\IOPRP165.IMG;1`
- `cdrom0:\IOP\SIO2MAN.IRX;1`
- `cdrom0:\IOP\PADMAN.IRX;1`
- `cdrom0:\IOP\MCMAN.IRX;1`
- `cdrom0:\IOP\MCSERV.IRX;1`
- `cdrom0:\IOP\LIBSD.IRX;1`
- `cdrom0:\IOP\MODMIDI.IRX;1`
- `cdrom0:\IOP\MODHSYN.IRX;1`
- `cdrom0:\IOP\SDRDRV.IRX;1`
- `cdrom0:\IOP\FSIOPSND.IRX;1`
- `AGETEC.PSS`
- `EROPEN.PSS`
- `ERDEMO.PSS`
- `TEXT0.PSS`
- `TEXT1.PSS`
- `STAFF.PSS`
- `cdrom0:\%s;1`
- `libmc: too old release of mcserv.irx`
- `libmc: too old release of mcman.irx`
- `.data`
