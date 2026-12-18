# Eternal Ring — RDRAM Memory-Location Passthrough Atlas

- **Boot ELF:** `SLUS_200.15` | **`$gp` Base:** `0x00360B70`
- **Indexed `$gp` Scalar Globals:** `228` | **Indexed RDRAM Singletons:** `452` | **Curated Semantic Locations:** `35`
- **C++20 Passthrough Header:** [`../include/kf4/kf4_rdram_passthrough.h`](../include/kf4/kf4_rdram_passthrough.h)
- **Machine-Readable Index:** [`RDRAM_PASSTHROUGH_ATLAS.json`](RDRAM_PASSTHROUGH_ATLAS.json)

## 1. Curated & High-Traffic RDRAM Singletons (`0x00240000 .. 0x01FFFFFF`)

| Guest Address | Name | Inferred / Verified Type | Subsystem | R / W / Addr | Top Readers / Writers | Semantic Purpose |
| :---: | :--- | :---: | :---: | :---: | :--- | :--- |
| `0x00348ED0` | `g_WorldEventFlagsBuffer` | `uint8_t[8192]` | `World_State_Flags` | `0/0/0` | `` | 8 KB bitfield/byte array storing world switches, doors, chests & boss flags |
| `0x00369970` | `g_SaveDataStagingBuffer` | `uint8_t[0x15400]` | `Save_MemoryCard` | `0/0/0` | `` | 87,040-byte checksummed /BESLES-50920 savegame staging buffer |
| `0x00389970` | `g_BgmStreamController` | `KF4BgmController` | `Audio_SPU2_IOP` | `0/0/0` | `` | 0x28-byte FSIOPSND.IRX BGM sequence transition controller (+0x10 active, +0x14 queued) |
| `0x00389A58` | `g_ActiveMapZoneResource` | `uint32_t` | `World_Disc_Streaming` | `0/0/0` | `` | Active map zone resource pointer & automap state |
| `0x0038C490` | `g_GameSessionController` | `KF4SessionController` | `Core_Engine_Loop` | `0/0/0` | `` | Master game session & modal state controller (+0x24 modal/menu/warp state) |
| `0x0038C560` | `g_ActiveMapSlotTable` | `KF4MapSlot[2]` | `World_Disc_Streaming` | `0/0/0` | `` | Dual-slot active .map streaming table |
| `0x0038C568` | `g_ActiveMapHeaderPtr` | `uint32_t` | `World_Disc_Streaming` | `0/0/0` | `` | Active .map header pointer (+0x60..+0x6C initial spawn XYZ + yaw) |
| `0x003E6600` | `g_EnemyAiBehaviorTable` | `uint32_t[]` | `Combat_Entities_AI` | `0/0/0` | `` | Monster/NPC .chr AI behavior vtable/class table |
| `0x003EEDD0` | `g_PositionalSfxEmitterPool` | `KF4SfxEmitter[128]` | `Audio_SPU2_IOP` | `0/0/0` | `` | 128 positional 3D sound effect emitters |
| `0x003FE5D0` | `g_Vu1CompositeViewProjMatrix` | `float[4][4]` | `GS_VU1_Renderer` | `0/0/0` | `` | Composite 4x4 View*Proj matrix built via sceVu0MulMatrix and uploaded to VU1 VF01..VF04 |
| `0x00413740` | `g_PlayerCharData` | `KF4PlayerCharData` | `Player_Camera_Input` | `0/0/0` | `` | Global player character state (pos XYZ, rot yaw/pitch, HP/MP, stamina, 10 equips, gold, exp, level) |
| `0x00413FB8` | `g_PlayerInventorySlots` | `uint16_t[]` | `UI_Menu_Inventory_HUD` | `0/0/0` | `` | Player inventory item slot array (sorted/filtered against g_ItemEquipParamSheet) |
| `0x00420890` | `g_ItemEquipParamSheet` | `uint32_t` | `Data_Params_Reflection` | `0/0/0` | `` | Loaded param/item_*.prm equipment parameter sheet |
| `0x00425C30` | `g_MenuPanelNodeRing` | `KF4MenuPanelNode[5]` | `UI_Menu_Inventory_HUD` | `0/0/0` | `` | Five 0x50-byte doubly-linked menu panel nodes (0x00425C30..0x00425D70) |
| `0x00431920` | `g_IniReflectionTable` | `KF4IniReflectionEntry[29]` | `Data_Params_Reflection` | `0/0/0` | `` | 29-entry Shift-JIS .ini key-to-setter reflection table |
| `0x004325D0` | `g_BootMenuGsDBuffDc` | `sceGsDBuffDc` | `GS_VU1_Renderer` | `0/0/0` | `` | Boot/Title/Language 640x256 double-buffer descriptor |
| `0x00438330` | `g_MapSlotBufferAllocTable` | `uint32_t[]` | `World_Disc_Streaming` | `0/0/0` | `` | RDRAM arena allocation table for dual .map streaming slots |
| `0x004383E0` | `g_ViewScreenMatrix` | `float[4][4]` | `Player_Camera_Input` | `0/0/0` | `` | Camera view-to-screen projection matrix (Mat4x4f) |
| `0x00438520` | `g_WorldToScreenMatrix` | `float[4][4]` | `Player_Camera_Input` | `0/0/0` | `` | Combined world-to-screen matrix (Mat4x4f) |
| `0x004386E0` | `g_CameraState` | `KF4CameraState` | `Player_Camera_Input` | `0/0/0` | `` | Active first-person camera pose, position, yaw/pitch, walk bob & FOV state |
| `0x00438E60` | `g_DungeonGsDBuffDc` | `sceGsDBuffDc` | `GS_VU1_Renderer` | `0/0/0` | `` | Active 3D dungeon gameplay sceGsDBuffDc double-buffer descriptor |
| `0x00441CB0` | `g_ResidentVU1ShaderA_Map` | `uint128_t[]` | `GS_VU1_Renderer` | `0/0/0` | `` | Resident VU1 microprogram Slot 0 (VMA 0x0000, 292 insns): Static .map & .omd world shader |
| `0x00442600` | `g_ResidentVU1ShaderB_Kick` | `uint128_t[]` | `GS_VU1_Renderer` | `0/0/0` | `` | Resident VU1 microprogram Slot 1 (VMA 0x13B0, 8 insns): Minimal state kick stub |
| `0x00442670` | `g_ResidentVU1ShaderC_Skin` | `uint128_t[]` | `GS_VU1_Renderer` | `0/0/0` | `` | Resident VU1 microprogram Slot 2 (VMA 0x1400, 560 insns): Skinned .chr & .arm shader |
| `0x00443820` | `g_ResidentVU1ShaderD_Fx` | `uint128_t[]` | `GS_VU1_Renderer` | `0/0/0` | `` | Resident VU1 microprogram Slot 3 (VMA 0x2D00, 164 insns): Magic projectile & translucent FX shader |
| `0x00443D70` | `g_ResidentVU1ShaderE_Phong` | `uint128_t[]` | `GS_VU1_Renderer` | `0/0/0` | `` | Resident VU1 microprogram Slot 4 (VMA 0x3800, 206 insns): Specular / environment-mapped shader |
| `0x0044D4C8` | `g_gpVif1ActiveBufferIdx` | `uint32_t` | `GS_VU1_Renderer` | `0/0/0` | `` | Double-buffered VIF1 DMA command ring index (0 or 1), $gp - 0x63A8 |
| `0x0044DD98` | `g_gpVif1ChainHeadPtrs` | `uint32_t[2]` | `GS_VU1_Renderer` | `0/0/0` | `` | Per-buffer VIF1 DMA source-chain head pointers, $gp - 0x5AD8 |
| `0x0044DDA0` | `g_gpVif1ChainTailPtrs` | `uint32_t[2]` | `GS_VU1_Renderer` | `0/0/0` | `` | Per-buffer VIF1 DMA source-chain tail write cursors, $gp - 0x5AD0 |
| `0x0044DDAC` | `g_gpVif1DmaBusyFlag` | `uint32_t` | `GS_VU1_Renderer` | `0/0/0` | `` | Non-zero while VIF1 -> VU1 -> GS FINISH chain is in flight, $gp - 0x5AC4 |
| `0x0044DDBC` | `g_gpVif1SubmissionDisabled` | `uint32_t` | `GS_VU1_Renderer` | `0/0/0` | `` | Non-zero suppresses VIF1 DMA chain submission in 0x00108698, $gp - 0x5AB4 |
| `0x0044E300` | `g_CdArchiveStreamHandles` | `KF4CdStreamHandle[2]` | `World_Disc_Streaming` | `0/0/0` | `` | Two 0x2C-byte DVD LSN stream handles for DATA/KF4_*.DAT (sceCdSeek/sceCdRead) |
| `0x004556B0` | `g_DialogSubtitleController` | `KF4DialogController` | `UI_Menu_Inventory_HUD` | `0/0/0` | `` | Subtitle & NPC dialog box state controller |
| `0x00471AD0` | `g_DynamicHeapArenaAllocator` | `KF4HeapArena` | `Memory_Heap_Allocator` | `0/0/0` | `` | Master dynamic RDRAM heap arena descriptor (~26.6 MB pool) |
| `0x005C64A0` | `g_FsiopsndCommandRingBuffer` | `uint32_t[]` | `Audio_SPU2_IOP` | `0/0/0` | `` | EE -> IOP SIF DMA command staging buffer for FSIOPSND.IRX sound driver |
| `0x00248880` | `g_Combat_00248880` | `uint32_t` | `Combat_Entities_AI` | `41/1629/402` | `sub_00184E68, sub_0018DA18, sub_00184E68` | Auto-recovered static singleton |
| `0x002488A0` | `g_Combat_002488A0` | `float` | `Combat_Entities_AI` | `26/1404/300` | `sub_00184E68, sub_0018CAD0, sub_00189A00` | Auto-recovered static singleton |
| `0x00355BE0` | `g_Combat_00355BE0` | `uint64_t` | `Combat_Entities_AI` | `292/0/146` | `sub_001AAE40, sub_0017DCC0` | Auto-recovered static singleton |
| `0x00355BD0` | `g_Combat_00355BD0` | `uint64_t` | `Combat_Entities_AI` | `258/0/129` | `sub_001914A8, sub_00192438` | Auto-recovered static singleton |
| `0x01ADE810` | `g_GS_01ADE810` | `uint32_t` | `GS_VU1_Renderer` | `122/108/71` | `sub_00165420, sub_00172390, sub_0016B6F0` | Auto-recovered static singleton |
| `0x0024889C` | `g_Combat_0024889C` | `uint8_t` | `Combat_Entities_AI` | `67/74/6` | `sub_001B6738, sub_0018FC78, sub_001A9DF8` | Auto-recovered static singleton |
| `0x002488C0` | `g_Combat_002488C0` | `uint16_t` | `Combat_Entities_AI` | `76/41/26` | `sub_001BA038, sub_00100C30, sub_001BA038` | Auto-recovered static singleton |
| `0x002CEAC0` | `g_GS_002CEAC0` | `uint32_t` | `GS_VU1_Renderer` | `85/33/21` | `sub_0010B188, sub_001144B8, sub_0010B188` | Auto-recovered static singleton |
| `0x00356020` | `g_Combat_00356020` | `uint64_t` | `Combat_Entities_AI` | `90/0/45` | `sub_001AB760, sub_001ABE20` | Auto-recovered static singleton |
| `0x00356030` | `g_Combat_00356030` | `uint64_t` | `Combat_Entities_AI` | `84/0/42` | `sub_001AB760, sub_001ACA68` | Auto-recovered static singleton |
| `0x0034B6E0` | `g_GS_0034B6E0` | `uint16_t` | `GS_VU1_Renderer` | `43/39/22` | `sub_0017BCB8, sub_0017BBB8, sub_0017BCB8` | Auto-recovered static singleton |
| `0x0034C0B0` | `g_Combat_0034C0B0` | `uint32_t` | `Combat_Entities_AI` | `0/0/84` | `sub_0019FD10, sub_0019BB08` | Auto-recovered static singleton |
| `0x01B76F80` | `g_Sony_01B76F80` | `uint32_t` | `Sony_SCE_SDK` | `23/38/14` | `SCE::scePadSetMainMode, SCE::scePadPortOpen, SCE::scePadSetMainMode` | Auto-recovered static singleton |
| `0x002CEAE0` | `g_GS_002CEAE0` | `uint32_t` | `GS_VU1_Renderer` | `35/21/0` | `sub_00106A38, sub_00104D48, sub_00104D48` | Auto-recovered static singleton |
| `0x01B31D80` | `g_GS_01B31D80` | `uint32_t` | `GS_VU1_Renderer` | `25/21/10` | `sub_001CA0C0, sub_001CA6E8, sub_001CA6E8` | Auto-recovered static singleton |
| `0x00355D10` | `g_Combat_00355D10` | `uint64_t` | `Combat_Entities_AI` | `36/0/18` | `sub_001914A8, sub_00192438` | Auto-recovered static singleton |
| `0x01B7A340` | `g_Sony_01B7A340` | `uint32_t` | `Sony_SCE_SDK` | `2/29/16` | `SCE::sceMcGetInfo, SCE::sceMcWrite, SCE::sceMcGetInfo` | Auto-recovered static singleton |
| `0x00351B38` | `g_Sony_00351B38` | `uint32_t` | `Sony_SCE_SDK` | `16/7/20` | `SCE::_clearOnce, SCE::_pictureData0, SCE::_motionComp0` | Auto-recovered static singleton |
| `0x003513D0` | `g_Sony_003513D0` | `uint32_t` | `Sony_SCE_SDK` | `40/1/0` | `SCE::sceCdInit, SCE::sceCdReadChain, SCE::sceCdSearchFile` | Auto-recovered static singleton |
| `0x01B7A2C0` | `g_Sony_01B7A2C0` | `uint32_t` | `Sony_SCE_SDK` | `16/3/22` | `SCE::sceMcInit, SCE::sceMcInit, SCE::sceMcWrite` | Auto-recovered static singleton |
| `0x0034BFA0` | `g_Combat_0034BFA0` | `uint32_t` | `Combat_Entities_AI` | `40/0/0` | `sub_0017DCC0, sub_0017E6A8` | Auto-recovered static singleton |
| `0x002608C0` | `g_GS_002608C0` | `uint16_t` | `GS_VU1_Renderer` | `22/4/13` | `sub_00129C70, sub_0017DA70, sub_0017CD20` | Auto-recovered static singleton |
| `0x003514FC` | `g_Sony_003514FC` | `uint32_t` | `Sony_SCE_SDK` | `36/1/0` | `SCE::sceMpegCreate, SCE::_dispRefImageField, SCE::_waitBdecOut` | Auto-recovered static singleton |
| `0x00354D70` | `g_Combat_00354D70` | `uint64_t` | `Combat_Entities_AI` | `24/0/12` | `sub_00158CF0, sub_00158DC0` | Auto-recovered static singleton |
| `0x01B73E30` | `g_RPG_01B73E30` | `uint32_t` | `RPG_Params_Menus` | `10/19/7` | `sub_001CB918, sub_001CBA08, sub_001CBA08` | Auto-recovered static singleton |
| `0x01B7A370` | `g_Sony_01B7A370` | `uint32_t` | `Sony_SCE_SDK` | `0/31/5` | `SCE::sceMcGetDir, SCE::sceMcSetFileInfo, SCE::sceMcGetDir` | Auto-recovered static singleton |
| `0x00351420` | `g_Sony_00351420` | `uint32_t` | `Sony_SCE_SDK` | `4/24/7` | `SCE::cd_callback, SCE::sceCdGetToc, SCE::cd_callback` | Auto-recovered static singleton |
| `0x003516EC` | `g_Sony_003516EC` | `uint32_t` | `Sony_SCE_SDK` | `33/2/0` | `SCE::_sequenceHeader, SCE::_pictureCodingExtension, SCE::_decMB0` | Auto-recovered static singleton |
| `0x00352008` | `g_Sony_00352008` | `uint32_t` | `Sony_SCE_SDK` | `17/17/1` | `SCE::sceMcOpen, SCE::sceMcMkdir, SCE::sceMcSync` | Auto-recovered static singleton |
| `0x0034D1B8` | `g_Combat_0034D1B8` | `int8_t` | `Combat_Entities_AI` | `18/0/16` | `sub_001C9680, sub_001C92D0` | Auto-recovered static singleton |

## 2. High-Traffic `$gp`-Relative Globals (`.sdata` / `.sbss`)

| Guest Address | `$gp` Offset | Name | Type | Subsystem | R / W | Init Value | Top Functions |
| :---: | :---: | :--- | :---: | :---: | :---: | :---: | :--- |
| `0x0035B810` | `-0x5360` | `g_gp_combat_0035B810` | `uint32_t` | `Combat_Entities_AI` | `220/2` | `0x00000000` | `sub_001000C0, sub_00189A00, sub_001A75D0` |
| `0x0035C518` | `-0x4658` | `g_gp_gs_0035C518` | `uint32_t` | `GS_VU1_Renderer` | `168/2` | `0x00000000` | `sub_0016E638, sub_00174F08, sub_0016EBF8` |
| `0x0035C4E4` | `-0x468C` | `g_gp_gs_0035C4E4` | `uint32_t` | `GS_VU1_Renderer` | `134/3` | `0x00000000` | `sub_00165420, sub_0016E638, sub_0016EBF8` |
| `0x0035B898` | `-0x52D8` | `g_gp_gs_0035B898` | `uint32_t` | `GS_VU1_Renderer` | `101/35` | `0x00000000` | `sub_0010B188, sub_00108E00, sub_0010B188` |
| `0x0035B828` | `-0x5348` | `g_gp_gs_0035B828` | `uint32_t` | `GS_VU1_Renderer` | `107/15` | `0x00000000` | `sub_001000C0, sub_00101F20, sub_00101F20` |
| `0x0035B82C` | `-0x5344` | `g_gp_gs_0035B82C` | `uint32_t` | `GS_VU1_Renderer` | `107/10` | `0x00000000` | `sub_001000C0, sub_00101F20, sub_0016EBF8` |
| `0x0035C4EC` | `-0x4684` | `g_gp_gs_0035C4EC` | `uint32_t` | `GS_VU1_Renderer` | `89/3` | `0x00000000` | `sub_00165420, sub_0016E638, sub_0016EBF8` |
| `0x0035B8F0` | `-0x5280` | `g_gp_combat_0035B8F0` | `uint32_t` | `Combat_Entities_AI` | `82/6` | `0x00000000` | `sub_001000C0, sub_00117418, sub_001C8ED0` |
| `0x0035B848` | `-0x5328` | `g_gp_combat_0035B848` | `uint32_t` | `Combat_Entities_AI` | `85/2` | `0x00000000` | `sub_00101270, sub_001012C8, sub_00116450` |
| `0x0035C554` | `-0x461C` | `g_gp_rpg_0035C554` | `uint32_t` | `RPG_Params_Menus` | `82/1` | `0x00000000` | `sub_001CB528, sub_001CCAB0, sub_001CBD00` |
| `0x0035C4F0` | `-0x4680` | `g_gp_gs_0035C4F0` | `uint32_t` | `GS_VU1_Renderer` | `70/7` | `0x00000000` | `sub_00165B48, sub_00165CA0, sub_0016EBF8` |
| `0x0035B830` | `-0x5340` | `g_gp_combat_0035B830` | `uint32_t` | `Combat_Entities_AI` | `64/6` | `0x00000000` | `sub_00101F20, sub_00103160, sub_0012F1D8` |
| `0x0035B8A0` | `-0x52D0` | `g_gp_combat_0035B8A0` | `uint32_t` | `Combat_Entities_AI` | `57/1` | `0x00000000` | `sub_00117418, sub_00128EB8, sub_00125B68` |
| `0x0035C4A8` | `-0x46C8` | `g_gp_gs_0035C4A8` | `uint32_t` | `GS_VU1_Renderer` | `56/2` | `0x00000000` | `sub_00163FC8, sub_001644F0, sub_00163CA8` |
| `0x0035B834` | `-0x533C` | `g_gp_combat_0035B834` | `uint32_t` | `Combat_Entities_AI` | `42/6` | `0x00000000` | `sub_00101F20, sub_00103160, sub_001C9680` |
| `0x0035B8E8` | `-0x5288` | `g_gp_combat_0035B8E8` | `uint32_t` | `Combat_Entities_AI` | `46/1` | `0x00000000` | `sub_001017B0, sub_0015F5F8, sub_00127E28` |
| `0x0035B8DC` | `-0x5294` | `g_gp_gs_0035B8DC` | `uint32_t` | `GS_VU1_Renderer` | `44/1` | `0x00000000` | `sub_001017B0, sub_0016DA60, sub_00119FE0` |
| `0x0035B920` | `-0x5250` | `g_gp_gs_0035B920` | `uint32_t` | `GS_VU1_Renderer` | `0/0` | `0x70002000` | `sub_0010B188, sub_00106A38` |
| `0x0035B8A8` | `-0x52C8` | `g_gp_combat_0035B8A8` | `uint32_t` | `Combat_Entities_AI` | `37/1` | `0x00000000` | `sub_00117418, sub_00125AF0, sub_001275B0` |
| `0x0035B824` | `-0x534C` | `g_gp_gs_0035B824` | `uint32_t` | `GS_VU1_Renderer` | `32/1` | `0x00000000` | `sub_001000C0, sub_001000C0, sub_00119FE0` |
| `0x0035B8A4` | `-0x52CC` | `g_gp_combat_0035B8A4` | `uint32_t` | `Combat_Entities_AI` | `30/1` | `0x00000000` | `sub_00117418, sub_001220A0, sub_001270E0` |
| `0x0035C48C` | `-0x46E4` | `g_gp_core_0035C48C` | `uint32_t` | `Core_Engine_Loop` | `26/4` | `0x00000000` | `sub_0010E690, sub_0010EC20, sub_0010E690` |
| `0x0035C4C4` | `-0x46AC` | `g_gp_gs_0035C4C4` | `uint32_t` | `GS_VU1_Renderer` | `26/1` | `0x00000000` | `sub_001649A0, sub_00164CA0, sub_00165218` |
| `0x0035B884` | `-0x52EC` | `g_gp_gs_0035B884` | `uint32_t` | `GS_VU1_Renderer` | `20/1` | `0x00000000` | `sub_00101160, sub_00100E00, sub_001122E8` |
| `0x0035C4D4` | `-0x469C` | `g_gp_gs_0035C4D4` | `uint32_t` | `GS_VU1_Renderer` | `11/8` | `0x00000000` | `sub_00165420, sub_0016E638, sub_0016CAC0` |
| `0x0035B8EC` | `-0x5284` | `g_gp_gs_0035B8EC` | `uint32_t` | `GS_VU1_Renderer` | `17/1` | `0x00000000` | `sub_001017B0, sub_001694A0, sub_0016BFB0` |
| `0x0035C4B8` | `-0x46B8` | `g_gp_gs_0035C4B8` | `uint32_t` | `GS_VU1_Renderer` | `10/7` | `0x00000000` | `sub_001644F0, sub_00164378, sub_001644F0` |
| `0x0035C4D8` | `-0x4698` | `g_gp_gs_0035C4D8` | `uint32_t` | `GS_VU1_Renderer` | `13/2` | `0x00000000` | `sub_0016C9A0, sub_001750F0, sub_0016CAC0` |
| `0x0035B878` | `-0x52F8` | `g_gp_fmv_0035B878` | `uint32_t` | `FMV_MPEG_Stream` | `12/1` | `0x00000000` | `sub_00101160, sub_00101F20, sub_00101ED0` |
| `0x0035B890` | `-0x52E0` | `g_gp_core_0035B890` | `uint32_t` | `Core_Engine_Loop` | `10/3` | `0x00000000` | `sub_00100F70, sub_00104300, sub_00104300` |
| `0x0035B8D0` | `-0x52A0` | `g_gp_gs_0035B8D0` | `uint32_t` | `GS_VU1_Renderer` | `12/1` | `0x00000000` | `sub_001017B0, sub_0012AA70, sub_0016BFB0` |
| `0x0035C370` | `-0x4800` | `g_gp_combat_0035C370` | `uint32_t` | `Combat_Entities_AI` | `10/2` | `0x00000000` | `sub_0017DA70, sub_0017C738, sub_0017C500` |
| `0x0035B8AC` | `-0x52C4` | `g_gp_combat_0035B8AC` | `uint32_t` | `Combat_Entities_AI` | `10/1` | `0x00000000` | `sub_00117418, sub_00117630, sub_001245A8` |
| `0x0035B8E0` | `-0x5290` | `g_gp_combat_0035B8E0` | `uint32_t` | `Combat_Entities_AI` | `10/1` | `0x00000000` | `sub_001017B0, sub_00125330, sub_00119FE0` |
| `0x0035C54C` | `-0x4624` | `g_gp_rpg_0035C54C` | `uint32_t` | `RPG_Params_Menus` | `6/5` | `0x00000000` | `sub_001BD028, sub_001BD258, sub_001BD258` |
| `0x0035B8CC` | `-0x52A4` | `g_gp_combat_0035B8CC` | `uint32_t` | `Combat_Entities_AI` | `9/1` | `0x00000000` | `sub_001635F8, sub_00120EF0, sub_0011C858` |
| `0x0035B940` | `-0x5230` | `g_gp_gs_0035B940` | `uint64_t` | `GS_VU1_Renderer` | `4/6` | `0x00000000` | `sub_00109738, sub_00109B88, sub_00109738` |
| `0x0035C520` | `-0x4650` | `g_gp_gs_0035C520` | `uint32_t` | `GS_VU1_Renderer` | `8/2` | `0x00000000` | `sub_001748E0, sub_00174C30, sub_00174AD0` |
| `0x0035B8C4` | `-0x52AC` | `g_gp_combat_0035B8C4` | `uint32_t` | `Combat_Entities_AI` | `6/3` | `0x00000000` | `sub_00117630, sub_00117FC0, sub_00117630` |
| `0x0035C4B0` | `-0x46C0` | `g_gp_gs_0035C4B0` | `uint32_t` | `GS_VU1_Renderer` | `5/4` | `0x00000000` | `sub_001644F0, sub_00164378, sub_001644F0` |
| `0x0035C540` | `-0x4630` | `g_gp_gs_0035C540` | `uint32_t` | `GS_VU1_Renderer` | `8/1` | `0x00000000` | `sub_001772E8, sub_00177480, sub_00177858` |
| `0x0035B8C8` | `-0x52A8` | `g_gp_combat_0035B8C8` | `uint32_t` | `Combat_Entities_AI` | `5/3` | `0x00000000` | `sub_00117630, sub_001198C0, sub_00117630` |
| `0x0035C4DC` | `-0x4694` | `g_gp_gs_0035C4DC` | `uint32_t` | `GS_VU1_Renderer` | `6/2` | `0x00000000` | `sub_0016C9F0, sub_001750F0, sub_0016C9F0` |
| `0x0035C504` | `-0x466C` | `g_gp_gs_0035C504` | `uint32_t` | `GS_VU1_Renderer` | `4/4` | `0x00000000` | `sub_00165420, sub_001680F0, sub_001680F0` |
| `0x0035C508` | `-0x4668` | `g_gp_gs_0035C508` | `uint32_t` | `GS_VU1_Renderer` | `4/4` | `0x00000000` | `sub_00165420, sub_001680F0, sub_001680F0` |
| `0x0035B864` | `-0x530C` | `g_gp_gs_0035B864` | `uint32_t` | `GS_VU1_Renderer` | `6/1` | `0x00000000` | `sub_00101270, sub_001000C0, sub_00100E00` |
| `0x0035B928` | `-0x5248` | `g_gp_core_0035B928` | `uint32_t` | `Core_Engine_Loop` | `4/3` | `0x000000D2` | `sub_00103F68, sub_00103F68` |
| `0x0035C548` | `-0x4628` | `g_gp_gs_0035C548` | `uint32_t` | `GS_VU1_Renderer` | `2/5` | `0x00000000` | `sub_00178C60, sub_001772D0, sub_00178C60` |
| `0x0035B8E4` | `-0x528C` | `g_gp_combat_0035B8E4` | `uint32_t` | `Combat_Entities_AI` | `4/2` | `0x00000000` | `sub_00101898, sub_001124E8, sub_001124E8` |
| `0x0035BB1C` | `-0x5054` | `g_gp_combat_0035BB1C` | `float` | `Combat_Entities_AI` | `6/0` | `0.54f` | `sub_0013E990, sub_0013EBA8` |
| `0x0035BF88` | `-0x4BE8` | `g_gp_combat_0035BF88` | `float` | `Combat_Entities_AI` | `6/0` | `10000.0f` | `sub_001527B0, sub_00151E70` |
| `0x0035C4BC` | `-0x46B4` | `g_gp_gs_0035C4BC` | `uint32_t` | `GS_VU1_Renderer` | `3/3` | `0x00000000` | `sub_00164398, sub_00164378, sub_00164398` |
| `0x0035C4E8` | `-0x4688` | `g_gp_gs_0035C4E8` | `uint32_t` | `GS_VU1_Renderer` | `1/5` | `0x00000000` | `sub_00165420, sub_0016E638, sub_00165580` |
| `0x0035B844` | `-0x532C` | `g_gp_gs_0035B844` | `uint32_t` | `GS_VU1_Renderer` | `4/1` | `0x00000000` | `sub_001000C0, sub_001000C0, sub_0017BCB8` |
| `0x0035B84C` | `-0x5324` | `g_gp_core_0035B84C` | `uint32_t` | `Core_Engine_Loop` | `3/2` | `0x00000000` | `sub_00101160, sub_001012C8, sub_001012C8` |
| `0x0035B85C` | `-0x5314` | `g_gp_core_0035B85C` | `uint32_t` | `Core_Engine_Loop` | `3/2` | `0x00000000` | `sub_00101160, sub_001012C8, sub_00101160` |
| `0x0035B880` | `-0x52F0` | `g_gp_fmv_0035B880` | `uint32_t` | `FMV_MPEG_Stream` | `3/2` | `0x00000000` | `sub_00101ED0, sub_00101F20` |
| `0x0035B894` | `-0x52DC` | `g_gp_core_0035B894` | `uint32_t` | `Core_Engine_Loop` | `3/2` | `0x00000000` | `sub_00100F70, sub_00104378, sub_00104378` |
| `0x0035B938` | `-0x5238` | `g_gp_core_0035B938` | `int16_t` | `Core_Engine_Loop` | `3/2` | `0x00000000` | `sub_00104300, sub_00104378, sub_00104378` |
| `0x0035C03C` | `-0x4B34` | `g_gp_combat_0035C03C` | `float` | `Combat_Entities_AI` | `5/0` | `0.4f` | `sub_00153B08` |
| `0x0035C1CC` | `-0x49A4` | `g_gp_gs_0035C1CC` | `uint32_t` | `GS_VU1_Renderer` | `2/3` | `0x00000000` | `sub_00164890, sub_00164960, sub_00164890` |
| `0x0035C3E4` | `-0x478C` | `g_gp_rpg_0035C3E4` | `uint32_t` | `RPG_Params_Menus` | `2/3` | `0x00000000` | `sub_001C5F40, sub_001C6F90, sub_001C6E30` |
| `0x0035C524` | `-0x464C` | `g_gp_gs_0035C524` | `uint32_t` | `GS_VU1_Renderer` | `2/3` | `0x00000000` | `sub_001765B0, sub_001765B0` |
| `0x0035C530` | `-0x4640` | `g_gp_gs_0035C530` | `uint32_t` | `GS_VU1_Renderer` | `4/1` | `0x00000000` | `sub_001772E8, sub_00177858, sub_00178028` |
| `0x0035B854` | `-0x531C` | `g_gp_core_0035B854` | `uint32_t` | `Core_Engine_Loop` | `2/2` | `0x00000000` | `sub_00101160, sub_001012C8, sub_00101270` |
