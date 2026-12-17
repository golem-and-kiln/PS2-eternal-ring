# Eternal Ring (`SLUS-20015`) Disc & Game Data Format Notes

## ISO 9660 Disc Layout (`2,264,496` sectors = `4,637,687,808` bytes)

| Disc File | LSN | Byte Size | Purpose |
| --- | ---: | ---: | --- |
| `SYSTEM.CNF` | `1,100,000` | `58` | Boot config (`BOOT2 = cdrom0:\SLUS_200.15;1`, `VER = 1.00`, `VMODE = NTSC`) |
| `SLUS_200.15` | `1,100,001` | `2,485,924` | Main Emotion Engine ELF |
| `IOPRP165.IMG` | `1,101,215` | `98,901` | Sony SDK 1.6.5 IOP replacement image |
| `IOP/FSIOPSND.IRX` | `1,101,264` | `47,553` | FromSoftware IOP sound driver |
| `IOP/LIBSD.IRX` | `1,101,288` | `24,909` | Sony `libsd` SPU2 IOP module |
| `IOP/MCMAN.IRX` | `1,101,301` | `82,021` | Memory card manager IOP module |
| `IOP/MCSERV.IRX` | `1,101,342` | `5,865` | Memory card SIF server IOP module |
| `IOP/MODHSYN.IRX` | `1,101,345` | `36,997` | Sony hardware synthesizer IOP module |
| `IOP/MODMIDI.IRX` | `1,101,364` | `19,557` | Sony MIDI sequence IOP module |
| `IOP/PADMAN.IRX` | `1,101,374` | `42,613` | DualShock 2 pad IOP module |
| `IOP/SDRDRV.IRX` | `1,101,395` | `6,865` | Sony sound RPC driver IOP module |
| `IOP/SIO2MAN.IRX` | `1,101,399` | `8,317` | SIO2 serial I/O IOP module |
| `ERDATA.BIN` | `1,101,404` | `432,832,512` | Primary game asset container (`211,344` sectors) |
| `VOICE/VOICEALL.ADX` | `1,312,748` | `467,734,528` | CRI ADX voice audio container |
| `AGETEC.PSS` | `1,541,134` | `6,766,596` | Publisher logo MPEG2/PSS movie |
| `EROPEN.PSS` | `1,544,439` | `60,620,804` | Opening intro MPEG2/PSS movie |
| `ERDEMO.PSS` | `1,574,040` | `55,721,988` | Demo / attract MPEG2/PSS movie |
| `TEXT0.PSS` | `1,601,249` | `110,051,332` | Cutscene MPEG2/PSS movie |
| `TEXT1.PSS` | `1,654,986` | `88,752,132` | Cutscene MPEG2/PSS movie |
| `STAFF.PSS` | `1,698,323` | `85,770,244` | Ending credits MPEG2/PSS movie |
| `DUMMY.OUT` | `1,740,204` | `1,073,741,824` | Disc padding file (1 GiB zero-fill to push assets to outer rim) |

## `ERDATA.BIN` Container Structure

Unlike *King's Field IV*'s `KF4.DAT` (which stores 64-byte named file records starting at offset `0x40`), `ERDATA.BIN` starts with an **unnamed sector-offset / sector-count TOC** (`(u32 sector_offset, u32 sector_count)` little-endian 8-byte pairs, zero-padded between groups).

Run `tools/extract_gamedata.py` to inspect `ERDATA.BIN`'s TOC entries into `build/gamedata/files.txt` (gitignored).
