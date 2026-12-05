#include "common.h"

typedef struct { char pad[0x14]; void *commands; } CommandObject;
#ifdef PORT
typedef struct { char pad[0x178]; void *field; } ViewObject;
#else
typedef struct { char pad[0x178]; s32 field; } ViewObject;
#endif
extern u32 gRaceState;
extern s8 D_800C81FF;
extern void *gRecords;
extern s32 D_800C81DC;
extern s32 D_800B7040;
extern s32 gMenuTaskSlots;
extern s32 D_800C5D24;
extern s32 D_800C5D28;
extern s32 D_800C5D2C;
extern s32 D_800C5D30;
extern void *gCamera;
#ifdef PORT
extern void *D_800AFA88;
#else
extern s32 D_800AFA88;
#endif
#ifdef PORT
extern void *D_800D05D8;
#else
extern s32 D_800D05D8;
#endif
extern void *D_800ADF80;
extern s32 gSelectStepMode;
extern s32 gSelectStepHandle;
extern u8 gNextItemSlotIdx;
extern u8 D_800C81FE;
extern u32 gDecodeBlk;
extern s32 gFadeDirection;
extern s32 D_800B0AE0;
extern s32 D_800C35C0;
extern s32 D_800C3504;
s32 view_set_rect();
void *view_get_ctx_id();
s32 scene_teardown();
s32 sceneStreamInitAndSwap();
s32 obj_get_owner();
s32 streamFreeMainPair();
void *gfx_get_dl();
s32 gfx_set_dl();
s32 gfx_push_mtx();
s32 view_gfx_setup();
s32 drawObjectFillAndZRects();
s32 updateScreenFade();
#ifdef PORT
void hud_build_dl(void *);
#else
void hud_build_dl(s32);
#endif
s32 getCurrentEntryAdjustedTime();
s32 startRaceStateSession();
s32 mtx_pool_alloc();
s32 drainCallbackList();
s32 nodeListRunCallbacks();
s32 selectCreateMenuObjects();
s32 streamOrderInit();
s32 streamBindObjectEntry();
s32 order_setup_objects();
void *findObjectById();
s32 streamProcessList();
s32 stream_arm_flush();
s32 stream_flush_if_pending();
s32 streamAllocHeadNode();
s32 freeStreamListHandle();
s32 loadBestSplitTimes();
s32 update_split_times();
s32 hiscore_update_season_standings();
s32 loadStringTable();
s32 object_free_blocks();
s32 initSelectState();
s32 select_state_free();
s32 updateMenuSequenceState();
s32 scene_boot_init();
s32 UpdateChannelDeltas();
s32 pack_tile_rows();
s32 build_glyph_lookup();
s32 unpackAllRecords();
s32 carStatePackRecord();
s32 recordGlyphPack();
s32 saveRaceToPak();
s32 taskOpen();
s32 orderEntryRelease();
s32 taskRecvMsg();
s32 pool_alloc_cleared_node();
s32 heapReleaseBlock();
s32 cont_port_is_connected(s32, s32);
s32 setResultsScreenActive();
s32 clearResultsScreenActive();
s32 guMtxF2L(s32 *, s32);
s32 guMtxIdent(s32);
s32 guOrthoF(s32 *, f32, f32, f32, f32, f32, f32, f32);
s32 osSetThreadPri(s32, s32);
s32 strCpy();
extern s32 gSceneSlot0;
extern void *gSceneSlot1;
extern u8 gSelectResetPending;
extern u8 gSelectResetFlag;
extern u8 select_reset_requested;
extern char D_800A13C0[];
extern void *gSelectState;
extern char D_800A14BC[];
extern s32 gStepStringTable;
extern u8 gStreamPhase;
extern char D_800A5268[];
extern char D_800A5274[];
extern char D_800A527C[];
extern char D_800A5284[];
extern char D_800A528C[];
extern char D_800A5294[];
extern char D_800A529C[];
extern char D_800A52A8[];
extern char D_800A52B4[];
extern char D_800A52C0[];
extern char D_800A52CC[];
extern char D_800A52D8[];
extern char D_800A52E4[];
extern u8 gGameState[];
extern u8 gOrderState[];
extern u8 stream_state[];
typedef struct { unsigned char pad_0[14]; unsigned short field_E; unsigned char pad_10[14]; unsigned short field_1E; unsigned char pad_20[12]; unsigned short field_2C; unsigned char pad_2E[4]; unsigned char field_32; unsigned char field_33; unsigned char pad_34[4]; unsigned short field_38; } __repair_record_D_800C35A0;
/* Runs the results/select screen: picks the summary text for the last race state, updates best split and season records, then loops per frame until the player leaves. */
void runResultsScreen(void)
{
  f32 projMtx[4][4];
  s32 *summaryText;
  u8 anyLeft;
  u32 bestSplit;
  void *sceneSlot;
  s32 wait_count_unused;
  s32 tmpSplit;
  s32 stepArg;
  s32 allSplitsSet;
  s32 step_arg_unused;
  u8 splitFaster;
  s32 splitsNonzero;
  s32 any_nonzero;
  s32 view_tmp;
  u8 bIdx;
  u16 recMode;
  u16 recModeB;
  u16 recModeC;
  u16 splitValue;
  u32 raceState;
  s32 *stepIndexPtr;
  void *viewObj;
  u8 portWasConnected;
  void *splitBase;
#ifdef PORT
void *view_field;
#else
s32 view_field;
#endif
  void *camObj1;
  void *camObj2;
  void *camObj0;
  void *camObj;
  void *cmdPtr;
  void *camObjB;
  void *camObjC;
  void *camObjD;
  void *camObjE;
  void *camObjF;
  s32 mtxAddr;
  void *gfxCtx;
  void *gfxDl;
  s32 portOffset;
  s32 slotIdx;
  u16 seasonCount;
  u8 sIdx;
  s32 mainTask;
  s32 timerTask;
  stepIndexPtr = &gSelectStepMode;
  summaryText = NULL;
  if ((gRaceState != 5) & (gRaceState != 0))
  {
    if (((u32) (gRaceState - 2)) >= 2U)
    {
      if (gRaceState != 6)
      {
        return;
      }
    }
  }
  {
    if (gRaceState == 6)
    {
      D_800C81FF = (s8) (*((u16 *) ((char *)gRecords + 14)));
      *((u16 *) ((char *)gRecords + 14)) = 1U;
      return;
    }
    mainTask = taskOpen(6, 2, 1);
    D_800C81DC = taskOpen(9, 2, 0x10);
    timerTask = taskOpen(4, 0, 1);
    if (gSceneSlot1 == NULL)
    {
      if (gSceneSlot0 == 0)
      {
        scene_boot_init();
      }
    }
    startRaceStateSession(1, 0, 0xF, 0xB4, 1, 0);
    slotIdx = 0;
    setResultsScreenActive();
    D_800B7040 = pool_alloc_cleared_node();
    streamAllocHeadNode();
    stream_arm_flush();
    streamOrderInit();
    selectCreateMenuObjects();
    order_setup_objects();
    do
    {
      *((s32 *) (((slotIdx & 255) * 4) + (stream_state + 0x5A72))) = 0;
      slotIdx += 1;
    }
    while (((u32) (slotIdx & 0xFF)) < 5U);
    gMenuTaskSlots = streamBindObjectEntry(2, &D_800A5274);
    D_800C5D24 = streamBindObjectEntry(2, &D_800A527C);
    D_800C5D28 = streamBindObjectEntry(1, &D_800A5284);
    D_800C5D2C = streamBindObjectEntry(1, &D_800A528C);
    D_800C5D30 = streamBindObjectEntry(0, &D_800A5294);
    camObj0 = findObjectById(4);
    viewObj = ((ViewObject *)camObj0)->field;
    gCamera = camObj0;
    D_800AFA88 = viewObj;
    camObj1 = findObjectById(1);
    viewObj = ((ViewObject *)camObj1)->field;
    gCamera = camObj1;
    D_800D05D8 = viewObj;
    camObj2 = findObjectById(1);
    #ifdef PORT
viewObj = ((ViewObject *)camObj2)->field;
#else
view_tmp = ((ViewObject *)camObj2)->field;
#endif
    #ifndef PORT
viewObj = (void *) view_tmp;
#endif
    gCamera = camObj2;
    D_800ADF80 = viewObj;
    if (gSelectStepMode != 0)
    {
      stepArg = ((s32 *) (&D_800A14BC))[*stepIndexPtr];
    
    gSelectStepHandle = loadStringTable(stepArg);}
    else
    {
      stepArg = gStepStringTable;
    
    gSelectStepHandle = loadStringTable(stepArg);}
    initSelectState();
    *((s8 *) (((char *) gSelectState) + 0x299)) = 0;
    *((s8 *) (((char *) gSelectState) + 0x29D)) = 1;
    *((s8 *) (((char *) gSelectState) + 0x298)) = 0;
    *((s8 *) (((char *) gSelectState) + 0x29C)) = 1;
    *((s8 *) (((char *) gSelectState) + 0x29B)) = 0;
    *((s8 *) (((char *) gSelectState) + 0x29A)) = 0;
    *((s8 *) (((char *) gSelectState) + 0x2BE)) = 0;
    if ((gSelectResetPending != 0) || ((gSelectResetFlag | select_reset_requested) != 0))
    {
      gNextItemSlotIdx = 0U;
      summaryText = &D_800A529C;
    }
    else
    {
      raceState = gRaceState;
      switch (raceState)
      {
        case 5:
          unpackAllRecords();
          summaryText = &D_800A52A8;
          gNextItemSlotIdx = 0U;
          if ((((__repair_record_D_800C35A0*)gRecords)->field_1E) == 7)
        {
          summaryText = &D_800A5268;
        }
          break;

        case 0:
          recMode = ((__repair_record_D_800C35A0*)gRecords)->field_1E;
          if ((recMode != 0) & (recMode < 5U))
        {
          gNextItemSlotIdx = 1U;
          summaryText = &D_800A52B4;
        }
        else
          if (recMode == 5)
        {
          gNextItemSlotIdx = 3U;
          summaryText = &D_800A52C0;
        }
        else
          if (recMode == 7)
        {
          summaryText = &D_800A5268;
        }
          break;

        case 3:
          recModeB = ((__repair_record_D_800C35A0*)gRecords)->field_1E;
          if ((recModeB != 0) & (recModeB < 5U))
        {
          carStatePackRecord();
          saveRaceToPak();
          gNextItemSlotIdx = 1U;
          summaryText = &D_800A52CC;
        }
        else
        {
          if (recModeB == 5)
          {
            splitBase = gOrderState + 0x7DB0;
            allSplitsSet = 1;
            if (((u8) D_800C81FE) < 8U)
            {
              bIdx = 0;
              do
              {
                allSplitsSet &= -((*((u16 *) (((char *) (((bIdx & 255) * 2) + splitBase)) + 0x10))) != 0);
                bIdx += 1;
              }
              while (((u32) (bIdx & 0xFF)) < 8U);
              if (allSplitsSet & 0xFF)
              {
                bestSplit = *((u32 *)splitBase);
                splitFaster = 0;
                if ((((u32) (*((u32 *) (((char *) splitBase) + 4)))) < bestSplit) && (((u32) (*((u32 *) (((char *) splitBase) + 8)))) < bestSplit))
                {
                  splitFaster = ((u32) (*((u32 *) (((char *) splitBase) + 0xC)))) < bestSplit;
                }

                if ((*((u16 *) ((char *)gRecords + 14))) == 2)
                {
                  tmpSplit = *((u32 *) (((char *) splitBase) + 4));
                  bestSplit = *((u32 *) (((char *) splitBase) + 8));
                  if (bestSplit < (u32)tmpSplit)
                  {
                    if (((u32) (*((u32 *) (((char *) splitBase) + 0xC)))) < bestSplit)
                    {
                      splitFaster = 1;
                    }
                  }
                }
                if (splitFaster != 0)
                {
                  seasonCount = ((__repair_record_D_800C35A0*)gRecords)->field_38;
                  if (seasonCount == 0)
                  {
                    ((__repair_record_D_800C35A0*)gRecords)->field_38 = (u16) (seasonCount + 1);
                  }
                }
                loadBestSplitTimes();
                goto block_56;
              }
            }
            else
            {
              splitsNonzero = 1;
              sIdx = 0;
              do
              {
                splitValue = *((u16 *) (((char *) (splitBase - (-((sIdx & 0xFF) * 2)))) + 0x20));
                sIdx += 1;
                splitsNonzero &= -(splitValue != 0);
                anyLeft = splitsNonzero & 0xFF;
              }
              while ((((u32) (sIdx & 0xFF)) < 4U) & (anyLeft != 0));
              if (anyLeft != 0)
              {
                update_split_times();
                block_56:
                hiscore_update_season_standings();

                UpdateChannelDeltas();
                saveRaceToPak();
              }
            }
          }
          gNextItemSlotIdx = 3U;
          summaryText = &D_800A52D8;
        }
          break;

        case 2:
          recModeC = ((__repair_record_D_800C35A0*)gRecords)->field_1E;
          if (recModeC == 5)
        {
          gNextItemSlotIdx = 3U;
          summaryText = &D_800A52E4;
        }
        else
          if (recModeC == 0)
        {
          recordGlyphPack(((__repair_record_D_800C35A0*)gRecords)->field_32);
          if ((*((u16 *) ((char *)gRecords + 14))) == raceState)
          {
            recordGlyphPack(((__repair_record_D_800C35A0*)gRecords)->field_33);
          }
          build_glyph_lookup();
          saveRaceToPak();
          gNextItemSlotIdx = 2U;
          summaryText = &D_800A5268;
        }
        else
          if ((recModeC != 0) & (recModeC < 5U))
        {
          pack_tile_rows();
          saveRaceToPak();
          gNextItemSlotIdx = 1U;
          summaryText = &D_800A5268;
        }
        else
          if (recModeC == 7)
        {
          summaryText = &D_800A52A8;
        }
          break;

      }

    }
    strCpy(gSelectState + 0x2AD, (gNextItemSlotIdx * 0x24) + ((u8 *) (&D_800A13C0)));
    strCpy(gSelectState + 0x2A1, summaryText);
    *((s8 *) (((char *) gSelectState) + 0x29E)) = 1;
    *((u8 *) (((char *) gSelectState) + 0x2A0)) = 0U;
    *((s8 *) (((char *) gSelectState) + 0x29F)) = 0;
    *((u8 *) (((char *) gSelectState) + 0x2BA)) = 0U;
    *((s8 *) (((char *) gSelectState) + 0x2BB)) = 0;
    *((s32 *) (((char *) gSelectState) + 0x288)) = 0;
    *((s32 *) (((char *) gSelectState) + 0x28C)) = 0;
    *((s32 *) (((char *) gSelectState) + 0x290)) = 0;
    *((s8 *) (((char *) gSelectState) + 0x2BD)) = -1;
    gFadeDirection = 0;
    do
    {
      sceneStreamInitAndSwap();
      taskRecvMsg(mainTask);
      streamProcessList();
      osSetThreadPri(D_800B0AE0, 6);
      camObj = findObjectById(0);
      gCamera = camObj;
      view_gfx_setup(((ViewObject *)camObj)->field);
      view_set_rect(*((void **) (((char *) gCamera) + 0x178)), gSceneSlot0);
      if ((*((s8 *) (((char *) gSelectState) + 0x2BD))) == 1)
      {
        *((s8 *) (((char *) gSelectState) + 0x2BD)) = 0;
        *((u8 *) (((char *) gSelectState) + 0x249)) = 3U;
      }
      if ((((*((u8 *) (((char *) gSelectState) + 0x249))) != 0) || ((*((s8 *) (((char *) gSelectState) + 0x2BD))) == (-1))) && ((*((u8 *) (((char *) gSelectState) + 0x2BA))) == 0))
      {
        drawObjectFillAndZRects(*((void **) (((char *) gCamera) + 0x178)), gSceneSlot1, 0);
      }
      else
      {
        gfxCtx = view_get_ctx_id(*((void **) (((char *) gCamera) + 0x178)));
        cmdPtr = ((CommandObject *)gfxCtx)->commands;
        ((CommandObject *)gfxCtx)->commands = (void *) (cmdPtr + 8);
        sceneSlot = gSceneSlot1;
        *((s32 *) (((char *) cmdPtr) + 0)) = (s32) ((((*((s16 *) (((char *) sceneSlot) + 4))) - 1) & 0xFFF) | 0xFF100000);
        *((s32 *) (((char *) cmdPtr) + 4)) = obj_get_owner(sceneSlot);
      }
      camObjB = findObjectById(2);
      gCamera = camObjB;
      slotIdx = 0;
      view_gfx_setup(((ViewObject *)camObjB)->field);
      view_set_rect(*((void **) (((char *) gCamera) + 0x178)), gSceneSlot0);
      camObjC = findObjectById(3);
      gCamera = camObjC;
      view_gfx_setup(((ViewObject *)camObjC)->field);
      camObjD = findObjectById(4);
      view_field = ((ViewObject *)camObjD)->field;
      gCamera = camObjD;
      view_gfx_setup(view_field);
      view_set_rect(*((void **) (((char *) gCamera) + 0x178)), gSceneSlot0);
      camObjE = findObjectById(1);
      gCamera = camObjE;
      view_gfx_setup(((ViewObject *)camObjE)->field);
      view_set_rect(*((void **) (((char *) gCamera) + 0x178)), gSceneSlot0);
      mtxAddr = mtx_pool_alloc();
      guMtxIdent(mtxAddr);
      gfxCtx = view_get_ctx_id(D_800ADF80);
      gfxDl = gfx_get_dl(gfxCtx);
      *((s32 *) (((char *) gfxDl) + 0)) = 0xDA380003;
      *((s32 *) (((char *) gfxDl) + 4)) = mtxAddr;
      gfx_set_dl(gfxCtx, gfxDl + 8);
      mtxAddr = mtx_pool_alloc();
      guOrthoF(&projMtx, (f32) (*((s16 *) (((char *) D_800ADF80) + 8))), (f32) (*((s16 *) (((char *) D_800ADF80) + 0xC))), (f32) (*((s16 *) (((char *) D_800ADF80) + 0xE))), (f32) (*((s16 *) (((char *) D_800ADF80) + 0xA))), -1.0f, 10.0f, 1.0f);
      guMtxF2L(&projMtx, mtxAddr);
      gfx_push_mtx(gfxCtx, mtxAddr);
      updateMenuSequenceState();
      updateScreenFade(D_800AFA88);
      portPollLoop:
      portOffset = (slotIdx & 255) * 0x10;

      portWasConnected = *((u8 *) ((gOrderState + 0x239C) + portOffset));
      if (portWasConnected != cont_port_is_connected(slotIdx & 255, 2))
      {
        *((gOrderState + 0x239D) + portOffset) = 1;
        *((s32 *) ((gOrderState + 0x2394) + portOffset)) = 0;
      }
      slotIdx += 1;
      if (((u32) (slotIdx & 0xFF)) < 4U)
      {
        goto portPollLoop;
      }
      if (D_800C35C0 != 0)
      {
        do
        {
          taskRecvMsg(D_800C81DC);
          tmpSplit = D_800C35C0 - 1;
          D_800C35C0 = tmpSplit;
        }
        while (tmpSplit != 0);
      }
      camObjF = findObjectById(2);
      gCamera = camObjF;
      if ((((__repair_record_D_800C35A0*)gRecords)->field_2C) & 2)
      {
        hud_build_dl(((ViewObject *)camObjF)->field);
      }
      if (getCurrentEntryAdjustedTime() < 0x78)
      {
        taskRecvMsg(timerTask);
      }
      *((s8 *) (((char *) gSelectState) + 0x234)) = 1;
    }
    while ((*((u8 *) (((char *) gSelectState) + 0x2A0))) == 0);
    if ((*((u8 *) (((char *) gSelectState) + 0x232))) != 0)
    {
      *((u8 *) (((char *) gSelectState) + 0x232)) = 0U;
    }
    select_state_free();
    object_free_blocks(gSelectStepHandle);
    freeStreamListHandle();
    stream_flush_if_pending();
    nodeListRunCallbacks(D_800B7040);
    heapReleaseBlock(D_800B7040);
    drainCallbackList();
    streamFreeMainPair();
    D_800C3504 = obj_get_owner(gSceneSlot1);
    if (gStreamPhase == 1)
    {
      gStreamPhase = 0;
    }
    if ((*((s16 *) (((char *) gSceneSlot1) + 4))) != 0x140)
    {
      scene_teardown();
    }
    orderEntryRelease(mainTask);
    orderEntryRelease(D_800C81DC);
    orderEntryRelease(timerTask);
    clearResultsScreenActive();
  }
}
