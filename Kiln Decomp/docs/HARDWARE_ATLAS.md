# Eternal Ring — Upfront PS2 Hardware & Call-Graph Atlas (`HARDWARE_ATLAS.md`)

- **Boot ELF:** `SLUS_200.15` (Entry `0x00100008`, `$gp = 0x00360b70`)
- **Functions Indexed:** `3,406` (analyzed in `0.219s`)
- **Data Function-Pointer Tables Indexed:** `167`
- **Static Hardware/DMA Hazards Flagged:** `1`

## 1. Flagged Static Hardware / DMA Hazards

| Function | Name | Hazard Signature |
| :--- | :--- | :--- |
| `0x00104548` | `sub_00104548` | `DMA_SOURCE_CHAIN_NONZERO_QWC(ch=GIF, chcr=0x105, tadr=unset_or_dyn, init_tag_id=0)` |

## 2. Direct Hardware & MMIO Touchpoints

| Hardware Group | Functions Touching MMIO |
| :--- | :--- |
| `DMAC_CTRL` (`7`) | `0x001c53d8` (sub_001C53D8), `0x001d4028` (sceSifInitCmd), `0x001d4740` (sceDmaReset), `0x001d4830` (sceDmaPutEnv), `0x001d4a40` (sceDmaPutStallAddr), `0x001e1d78` (_ch3dmaCSC), `0x001e1e28` (_doCSC2) |
| `DMA_FROMIPU` (`12`) | `0x001c7578` (sub_001C7578), `0x001c7bd8` (sub_001C7BD8), `0x001c7cd8` (sub_001C7CD8), `0x001db848` (sceMpegInit), `0x001dc498` (_clearEach), `0x001ded20` (_waitBdecOut), `0x001df6a8` (_decMB0), `0x001e1c98` (_doCSC) _(+4 more)_ |
| `DMA_FROMSPR` (`1`) | `0x001e15c8` (_cpr8) |
| `DMA_GIF` (`71`) | `0x001000c0` (sub_001000C0), `0x00101cc0` (sub_00101CC0), `0x00101dc8` (sub_00101DC8), `0x00101f20` (sub_00101F20), `0x00103160` (sub_00103160), `0x00104478` (sub_00104478), `0x00104548` (sub_00104548), `0x0010ec20` (sub_0010EC20) _(+63 more)_ |
| `DMA_SIF0` (`1`) | `0x001d4028` (sceSifInitCmd) |
| `DMA_TOIPU` (`17`) | `0x001c75c0` (sub_001C75C0), `0x001c7630` (sub_001C7630), `0x001c77a8` (sub_001C77A8), `0x001c79d8` (sub_001C79D8), `0x001c7bd8` (sub_001C7BD8), `0x001c7cd8` (sub_001C7CD8), `0x001c7ff0` (sub_001C7FF0), `0x001c8460` (sub_001C8460) _(+9 more)_ |
| `DMA_TOSPR` (`4`) | `0x001dc498` (_clearEach), `0x001dcf60` (_motionComp0), `0x001df1b0` (_pictureData0), `0x001e15c8` (_cpr8) |
| `DMA_VIF1` (`7`) | `0x00107bf8` (sub_00107BF8), `0x00107f50` (sub_00107F50), `0x001082a0` (sub_001082A0), `0x00109398` (sub_00109398), `0x0010f9c8` (sub_0010F9C8), `0x001cec80` (sceGsSyncPath), `0x001cf5d0` (SCE::internal_sub_001CF5D0) |
| `GIF_CTRL` (`61`) | `0x00101cc0` (sub_00101CC0), `0x00101dc8` (sub_00101DC8), `0x00101f20` (sub_00101F20), `0x00111780` (sub_00111780), `0x00111cb0` (sub_00111CB0), `0x00111f50` (sub_00111F50), `0x00112160` (sub_00112160), `0x00115ce8` (sub_00115CE8) _(+53 more)_ |
| `GS_PRIV` (`5`) | `0x001c6e30` (sub_001C6E30), `0x001ce130` (sceGsResetGraph), `0x001ce548` (sceGsPutDispEnv), `0x001cebe8` (sceGsSyncV), `0x001cf5d0` (SCE::internal_sub_001CF5D0) |
| `INTC` (`2`) | `0x001d05d0` (VSync), `0x001d0608` (VSync2) |
| `IPU` (`25`) | `0x001c7bd8` (sub_001C7BD8), `0x001c7cd8` (sub_001C7CD8), `0x001c8460` (sub_001C8460), `0x001dc498` (_clearEach), `0x001dcc38` (_setDefaultQM), `0x001decf8` (_ipuSetMPEG1), `0x001ded20` (_waitBdecOut), `0x001df6a8` (_decMB0) _(+17 more)_ |
| `MMIO_OTHER` (`10`) | `0x001c7578` (sub_001C7578), `0x001c75c0` (sub_001C75C0), `0x001ce280` (sceGsResetPath), `0x001cf5d0` (SCE::internal_sub_001CF5D0), `0x001d1198` (kputchar), `0x001d5e38` (sceDevVif0PutFifo), `0x001d61c0` (sceDevVif1PutFifo), `0x001d6220` (sceDevVif1GetFifo) _(+2 more)_ |
| `SPR` (`56`) | `0x00103f68` (sub_00103F68), `0x00104548` (sub_00104548), `0x00104d48` (sub_00104D48), `0x00106230` (sub_00106230), `0x00106a38` (sub_00106A38), `0x00107be0` (sub_00107BE0), `0x00108518` (sub_00108518), `0x00108798` (sub_00108798) _(+48 more)_ |
| `TIMER` (`2`) | `0x00111660` (sub_00111660), `0x001116e0` (sub_001116E0) |
| `VIF_REGS` (`19`) | `0x001ce280` (sceGsResetPath), `0x001cec80` (sceGsSyncPath), `0x001cf5d0` (SCE::internal_sub_001CF5D0), `0x001d5b68` (sceDevVif0Reset), `0x001d5b90` (sceDevVif0Pause), `0x001d5bf8` (sceDevVif0Continue), `0x001d5c38` (sceDevVif0PutErr), `0x001d5c68` (sceDevVif0Sync) _(+11 more)_ |

## 3. Indirect `JALR` Dispatch Tables Resolved

| Caller | Name | Table Address | Targets |
| :--- | :--- | :--- | :--- |
| `0x00114c98` | `sub_00114C98` | `0x0032ec70` | `0x00114e30` (sub_00114E30), `0x00115000` (sub_00115000), `0x00114e30` (sub_00114E30), `0x00114e30` (sub_00114E30), `0x00114e30` (sub_00114E30), `0x00114e30` (sub_00114E30) _(+10 more)_ |
| `0x00117fc0` | `sub_00117FC0` | `0x0032ecb0` | `0x001198b0` (sub_001198B0), `0x001198b0` (sub_001198B0), `0x001198b0` (sub_001198B0), `0x001198b0` (sub_001198B0), `0x001198b8` (sub_001198B8), `0x001198b0` (sub_001198B0) _(+26 more)_ |
| `0x00119df0` | `sub_00119DF0` | `0x00354214` | `0x00119e48` (sub_00119E48), `0x00119e58` (sub_00119E58), `0x00119f18` (sub_00119F18), `0x00119f18` (sub_00119F18), `0x00119f18` (sub_00119F18), `0x00119f18` (sub_00119F18) _(+26 more)_ |
| `0x00125330` | `sub_00125330` | `0x0032f080` | `0x001254f0` (sub_001254F0), `0x001254f8` (sub_001254F8), `0x00125790` (sub_00125790), `0x00125a00` (sub_00125A00), `0x001257e8` (sub_001257E8), `0x001254e8` (sub_001254E8) _(+26 more)_ |
| `0x00126338` | `sub_00126338` | `0x0032f210` | `0x00126518` (sub_00126518), `0x00126520` (sub_00126520), `0x00126728` (sub_00126728), `0x00126828` (sub_00126828), `0x001268f0` (sub_001268F0), `0x00126510` (sub_00126510) _(+26 more)_ |
| `0x00128940` | `sub_00128940` | `0x0032f3a0` | `0x00128a08` (sub_00128A08), `0x00128a18` (sub_00128A18), `0x00128a08` (sub_00128A08), `0x00128a08` (sub_00128A08), `0x00128eb0` (sub_00128EB0), `0x00128a08` (sub_00128A08) _(+26 more)_ |
| `0x0012aa70` | `sub_0012AA70` | `0x003544a4` | `0x0012ac00` (sub_0012AC00) |
| `0x00131088` | `sub_00131088` | `0x003544f4` | `0x001310f8` (sub_001310F8), `0x00131100` (sub_00131100), `0x00131108` (sub_00131108), `0x00131110` (sub_00131110) |
| `0x00131140` | `sub_00131140` | `0x00354514` | `0x001311b0` (sub_001311B0), `0x001311b8` (sub_001311B8), `0x001311c0` (sub_001311C0) |
| `0x001311c0` | `sub_001311C0` | `0x00354534` | `0x00131278` (sub_00131278), `0x00131280` (sub_00131280), `0x00131288` (sub_00131288) |
| `0x001312d0` | `sub_001312D0` | `0x00354554` | `0x00131340` (sub_00131340), `0x00131348` (sub_00131348), `0x00131350` (sub_00131350) |
| `0x00131d40` | `sub_00131D40` | `0x0032f550` | `0x00132020` (sub_00132020), `0x00132060` (sub_00132060) |
| `0x00138a20` | `sub_00138A20` | `0x00354774` | `0x00138b10` (sub_00138B10), `0x00138b28` (sub_00138B28) |
| `0x00139b38` | `sub_00139B38` | `0x00354794` | `0x00139bb0` (sub_00139BB0), `0x00139bd8` (sub_00139BD8) |
| `0x0013ad40` | `sub_0013AD40` | `0x00354810` | `0x0013adec` (sub_0013ADEC), `0x0013ae38` (sub_0013AE38), `0x0013ae68` (sub_0013AE68) |
| `0x0013bd90` | `sub_0013BD90` | `0x00354834` | `0x0013bdf0` (sub_0013BDF0), `0x0013c080` (sub_0013C080) |
| `0x0013d088` | `sub_0013D088` | `0x00354874` | `0x0013d260` (sub_0013D260), `0x0013d2c8` (sub_0013D2C8) |
| `0x0013d4d0` | `sub_0013D4D0` | `0x00354890` | `0x0013d520` (sub_0013D520), `0x0013d520` (sub_0013D520), `0x0013d520` (sub_0013D520), `0x0013d520` (sub_0013D520), `0x0013d520` (sub_0013D520), `0x0013d520` (sub_0013D520) _(+3 more)_ |
| `0x0013d550` | `sub_0013D550` | `0x003548d4` | `0x0013d5a0` (sub_0013D5A0), `0x0013d5a0` (sub_0013D5A0), `0x0013d5a0` (sub_0013D5A0), `0x0013d5a0` (sub_0013D5A0), `0x0013d5a0` (sub_0013D5A0), `0x0013d5a0` (sub_0013D5A0) _(+4 more)_ |
| `0x001475e0` | `sub_001475E0` | `0x003549d0` | `0x00147670` (sub_00147670) |
| `0x0014f618` | `sub_0014F618` | `0x00354a70` | `0x0014f644` (sub_0014F644), `0x0014f64c` (sub_0014F64C), `0x0014f654` (sub_0014F654), `0x0014f65c` (sub_0014F65C), `0x0014f664` (sub_0014F664), `0x0014f66c` (sub_0014F66C) |
| `0x001583f8` | `sub_001583F8` | `0x003306e8` | `0x001585c8` (sub_001585C8), `0x00158680` (sub_00158680), `0x00158788` (sub_00158788), `0x00158890` (sub_00158890) |
| `0x00158480` | `sub_00158480` | `0x003306d8` | `0x00158590` (sub_00158590), `0x00158598` (sub_00158598), `0x001585a8` (sub_001585A8), `0x001585b8` (sub_001585B8) |
| `0x00158c38` | `sub_00158C38` | `0x00330738` | `0x00158cf0` (sub_00158CF0), `0x00158d40` (sub_00158D40), `0x00158df8` (sub_00158DF8), `0x00158fc8` (sub_00158FC8), `0x00159188` (sub_00159188), `0x00159238` (sub_00159238) _(+26 more)_ |
| `0x00158c70` | `sub_00158C70` | `0x00330830` | `0x00158d38` (sub_00158D38), `0x00158dc0` (sub_00158DC0), `0x00158f18` (sub_00158F18), `0x00159070` (sub_00159070), `0x00159230` (sub_00159230), `0x00159230` (sub_00159230) _(+26 more)_ |
| `0x0015ef70` | `sub_0015EF70` | `0x00330928` | `0x0015f000` (sub_0015F000), `0x0015f1a0` (sub_0015F1A0), `0x0015f2b0` (sub_0015F2B0), `0x0015f408` (sub_0015F408) |
| `0x0015f880` | `sub_0015F880` | `0x00330938` | `0x0015f958` (sub_0015F958), `0x0015fd28` (sub_0015FD28) |
| `0x00164398` | `sub_00164398` | `0x00354e44` | `0x001644f0` (sub_001644F0) |
| `0x00165580` | `sub_00165580` | `0x00348344` | `0x00171880` (sub_00171880), `0x001717a8` (sub_001717A8), `0x00171aa8` (sub_00171AA8), `0x00171d38` (sub_00171D38), `0x001727d0` (sub_001727D0), `0x001729e0` (sub_001729E0) _(+9 more)_ |
| `0x00165670` | `sub_00165670` | `0x00354e64` | `0x00165b34` (sub_00165B34) |
| `0x00171880` | `sub_00171880` | `0x00355374` | `0x001719e8` (sub_001719E8) |
| `0x00173a20` | `sub_00173A20` | `0x00355754` | `0x00174058` (sub_00174058), `0x001740a8` (sub_001740A8), `0x001740f8` (sub_001740F8) |
| `0x00176a98` | `sub_00176A98` | `0x00349640` | `0x00176ce0` (sub_00176CE0), `0x00176d90` (sub_00176D90), `0x00176e78` (sub_00176E78), `0x00176ce0` (sub_00176CE0), `0x00176ce0` (sub_00176CE0), `0x00176ce0` (sub_00176CE0) _(+10 more)_ |
| `0x00176e78` | `sub_00176E78` | `0x00349680` | `0x00176f98` (sub_00176F98), `0x00176ff8` (sub_00176FF8), `0x00177070` (sub_00177070), `0x00176f98` (sub_00176F98), `0x00176f98` (sub_00176F98), `0x00176f98` (sub_00176F98) _(+10 more)_ |
| `0x0017c738` | `sub_0017C738` | `0x0034bb20` | `0x0017cbd0` (sub_0017CBD0), `0x0017cbf8` (sub_0017CBF8), `0x0017cc20` (sub_0017CC20) |
| `0x0017d930` | `sub_0017D930` | `0x00355a60` | `0x0017d958` (sub_0017D958), `0x0017d960` (sub_0017D960), `0x0017d960` (sub_0017D960), `0x0017d960` (sub_0017D960), `0x0017d960` (sub_0017D960), `0x0017d960` (sub_0017D960) _(+26 more)_ |
| `0x0017da38` | `sub_0017DA38` | `0x0034bb30` | `0x0017db98` (sub_0017DB98), `0x0017e578` (sub_0017E578), `0x0017f570` (sub_0017F570), `0x0017fac8` (sub_0017FAC8), `0x0017fca8` (sub_0017FCA8), `0x0017fe28` (sub_0017FE28) _(+26 more)_ |
| `0x0017da70` | `sub_0017DA70` | `0x0034bd68` | `0x0017dbe8` (sub_0017DBE8), `0x0017e5c8` (sub_0017E5C8), `0x0017f580` (sub_0017F580), `0x0017faf0` (sub_0017FAF0), `0x0017fce8` (sub_0017FCE8), `0x0017fe48` (sub_0017FE48) _(+26 more)_ |
| `0x0017dbe8` | `sub_0017DBE8` | `0x0034c0e0` | `0x0017dc30` (sub_0017DC30), `0x0017dcc0` (sub_0017DCC0), `0x0017e1c8` (sub_0017E1C8) |
| `0x0017e5c8` | `sub_0017E5C8` | `0x0034c0f0` | `0x0017e610` (sub_0017E610), `0x0017e6a8` (sub_0017E6A8), `0x0017ed40` (sub_0017ED40), `0x0017f3c0` (sub_0017F3C0) |
