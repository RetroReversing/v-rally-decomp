#include "common.h"

typedef struct Game { u8 pad0[0xE]; u16 e; u8 pad10[0xE]; u16 mode; u8 pad20[0xC]; u16 flags; } Game;
extern s32 *D_800C8048;
extern Game *gRecords;
extern void *gCamera;
extern void *gEntList;
extern char D_800C7950[];
extern unsigned char gPendingSelectAction;
extern int D_800AFA6C;
extern unsigned short D_800C3630;
extern unsigned char gIntroTimerStep;
extern int gPhysDt;
extern int D_800B65EC;
extern int D_800B65F0;
extern int D_800B65F4;
extern int D_800B7040;
extern int D_800C34F4;
extern int D_800B6AFC;
extern int D_800C8374;
extern int D_800AFA50;
extern unsigned char D_800C8120;
extern int D_800C35C0;
extern int gMenuObjectPool;
extern signed char D_800C5E54;
extern float gSpeedAccum;
extern float D_800C35D8;
extern int gSoundState;
extern int D_800B0AE0;
extern short D_800B5B50;
s32 view_set_rect();
s32 objStepAndSwapBuffers();
s32 sceneStreamInitAndSwap();
s32 scene_switch();
s32 order_recv_msg();
s32 video_mode_setup();
s32 view_gfx_setup();
s32 drawObjectFillAndZRects();
s32 gameShutdownSubsystems();
s32 updateCameraDistances();
s32 hud_build_dl();
s32 getCurrentEntryAdjustedTime();
s32 timingSampleRecord();
s32 timingRecordSample();
s32 raceFrameHook();
s32 startRaceStateSession();
s32 stream_alloc_slots();
s32 tickFrameCounters();
s32 initAllCars();
void *list_find_node(void **, u8 *);
s32 carListSetFlag10();
s32 orderListClearFlags();
s32 orderListWalkToTail();
s32 stream_release_head_entry();
s32 race_update_cars_gated();
s32 getTexturePack();
s32 updateRaceViewCameras();
s32 race_tick_voices_and_spawns();
s32 streamUpdateVoiceVolume();
s32 cameraSetupFromRecord();
void buildMenuWidgets(u8);
s32 race_draw_views();
s32 streamOrderInit();
s32 order_setup_objects();
s32 bindActiveCarsToObjects();
void *findObjectById();
s32 streamProcessList();
s32 activateCameraAndClearZ();
s32 racePauseInputUpdate();
s32 init_race_ui();
s32 updateRecordScreen();
s32 recordsLoadRandomSlot();
s32 race_check_finish();
s32 updateRaceState();
s32 records_mode_update();
s32 recordsBuildBitWords();
s32 gameScreenStart();
s32 raceRunPendingSelectAction();
s32 restoreRecordBlockFromState();
s32 hud_draw_air_stats();
s32 rect_hud_setup();
s32 poolAlloc();
s32 heapFreeBlock();
s32 heapQueryFreeSize();
s32 taskOpen();
s32 orderEntryRelease();
s32 taskRecvMsg();
s32 pool_alloc_cleared_node();
s32 nodeListForEach();
s32 resolvePath();
s32 order_state_reset();
s32 input_get_buttons();
s32 start_track_voices();
s32 voicesSetIdleParams();
s32 MusSetMasterVolume();
s32 voiceSetVolumeByKey();
s32 func_80086DE8();
s32 osGetTime();
s32 osSetThreadPri();
s32 osViBlack();
extern s32 gSceneSlot0;
extern s32 gSceneSlot1;
extern s32 gSceneSlot2;
extern s32 gFreeHeap1;
extern s32 gFreeHeap2;
extern s32 *gTimerCallback;
extern s8 gTimerStarted;
extern s32 gSceneHeapBlock;
extern s32 gPadFlags;
extern s32 gRecordTimeScale;
extern s32 gRaceFlags;
extern void *gRaceCtx;
extern s32 gOverlayFrames;
extern char D_800A3F9C[];
extern char D_800A3FAC[];
extern char D_800A3FB8[];
extern char D_800A3FC0[];
extern char gOrderState[];
extern char stream_state[];
extern s32 timerServiceTick;
extern s32 setObjDirectValue;
typedef struct PNode { u8 pad0[4]; struct PNode *next; u8 pad8[0x40]; s32 *p48; } PNode;
/* Runs one race session: sets up the scene, tasks and HUD, loops per frame until the race ends, then tears everything down. */
void race_session_run(void)
{
  s32 *prev_timer_cb;
  s32 init_flag;
  s32 task_render;
  s32 task_timer;
  s32 task_main;
  s32 head_node;
  s32 wait_count;
  s32 frame_counter;
  s32 frame_slot;
  u32 mode_snapshot;
  s32 start_mode;
  u16 timer_tick;
  s32 car_index;
  s32 voice_key;
  PNode *cur_node;
  PNode *pad_node;
  void *track_ptr;
  void *cam_obj;
  void *view_obj;
  void *hud_entry_a;
  void *hud_entry_b;
  void *focus_obj;
  gPendingSelectAction = 0U;
  D_800AFA6C = 0;
  D_800C3630 = 0U;
  frame_counter = 0;
  if (gIntroTimerStep == 2)
  {
    gRecordTimeScale = 0x19;
    gPhysDt = 0x10;
  }
  else
  {
    gRecordTimeScale = 0x19;
    gPhysDt = 0x18;
  }
  scene_switch(0, 0x2810);
  video_mode_setup(gSceneSlot2, 1);
  gSceneSlot0 = gSceneSlot2;
  gSceneSlot1 = gSceneSlot2;
  gameScreenStart();
  task_main = taskOpen(6, 2, 1);
  task_render = taskOpen(9, 2, 0x10);
  task_timer = taskOpen(4, 0, 1);
  if (gSceneHeapBlock == 2)
  {
    gSceneHeapBlock = poolAlloc(3, 0x54C70);
  }
  records_mode_update();
  head_node = pool_alloc_cleared_node();
  D_800B65EC = -0x46;
  D_800B65F0 = 0;
  D_800B65F4 = 0x46;
  start_mode = *((u16 *) (((char *) gRecords) + 0x1E));
  *(s32 *)0x800B7040 = head_node;
  D_800C34F4 = 0;
  D_800B6AFC = 0;
  if (start_mode == 7)
  {
    recordsLoadRandomSlot();
    gRecords->e = 1U;
    startRaceStateSession(0, 0, 9, 0xB4, 1, 0);
    stream_alloc_slots(D_800C8374);
    streamOrderInit();
    buildMenuWidgets(0);
    init_flag = 1;
    gRecords->mode = 7U;
  }
  else
  {
    startRaceStateSession(0, 0, 9, 0xB4, 1, 0);
    stream_alloc_slots(D_800C8374);
    streamOrderInit();
    buildMenuWidgets(0);
    init_flag = 0;
  }
  menuUpdateFrame(init_flag);
  orderListWalkToTail();
  initAllCars();
  car_index = *((u8 *) (((char *) gRecords) + 0xF));
  recordsBuildBitWords();
  carListSetFlag10();
  streamUpdateVoiceVolume();
  if (((u32) (gRecords->mode - 7)) < 2U)
  {
    orderListClearFlags();
    cur_node = **((PNode ***) (gOrderState + 0x73F0));
    gPadFlags = *cur_node->p48;
    *cur_node->p48 = 0;
    if ((gRecords->mode == 7) && (gRecords->e == 2))
    {
      cur_node = cur_node->next; *cur_node->p48 = 1;
    }
    if (gRecords->mode == 8)
    {
      gRecords->e = 1U;
    }
  }
  bindActiveCarsToObjects();
  if (((u32) (gRecords->mode - 7)) < 2U)
  {
    pad_node = **((PNode ***) (gOrderState + 0x73F0));
    *pad_node->p48 = gPadFlags;
    mode_snapshot = gRecords->mode;
    if (mode_snapshot == 7)
    {
      if (gRecords->e == 2)
      {
        pad_node = pad_node->next; *pad_node->p48 = 6;
      }
      if (gRecords->mode == mode_snapshot)
      {
        resolvePath(&D_800A3F9C);
        D_800AFA50 = getTexturePack(&D_800A3FAC, 0);
      }
    }
  }
  init_race_ui();
  D_800C8120 = 1U;
  D_800C35C0 = 0;
  gPadFlags = 1;
  order_state_reset();
  if (gSceneHeapBlock != 2)
  {
    heapFreeBlock(gSceneHeapBlock);
  }
  gSceneHeapBlock = 2;
  scene_switch(0, 0x220E);
  order_setup_objects();
  updateRecordScreen();
  gFreeHeap1 = heapQueryFreeSize(1);
  gFreeHeap2 = heapQueryFreeSize(2);
  if (gRecords->mode == 7)
  {
    gPadFlags |= 0xA01;
    nodeListForEach(gMenuObjectPool, &setObjDirectValue, 3);
    rect_hud_setup();
  }
  prev_timer_cb = D_800C8048;
  gOverlayFrames = 0;
  D_800C8048 = &timerServiceTick;
  gTimerStarted = 0;
  gTimerCallback = prev_timer_cb;
  osViBlack(1);
  D_800C5E54 = 4;
  order_recv_msg();
  gCamera = cam_obj = findObjectById(0);
  drawObjectFillAndZRects(((struct { u8 pad[0x178]; s32 x; } *) cam_obj)->x, gSceneSlot1, gSceneSlot2);
  objStepAndSwapBuffers(gSceneSlot0, *((s32 *) (((char *) gCamera) + 0x178)));
  taskRecvMsg(task_render);
  sceneStreamInitAndSwap();
  taskRecvMsg(task_main);
  drawObjectFillAndZRects(*((s32 *) (((char *) gCamera) + 0x178)), gSceneSlot1, gSceneSlot2);
  objStepAndSwapBuffers(gSceneSlot0, *((s32 *) (((char *) gCamera) + 0x178)));
  taskRecvMsg(task_render);
  if (D_800C8120 != 0)
  {
    track_ptr = &D_800C35D8;
    car_index = (car_index - 1) * 2;
    do
    {
      if (((gRecords->mode == 7) && (!(gRaceFlags & 0x80))) && (D_800C5E54 == 0))
      {
        gRaceFlags |= 0x80;
        voicesSetIdleParams(1);
        start_track_voices(D_800C7950);
        func_80086DE8((s32) (gSpeedAccum * 80.0f));
      }
      if (!(gRaceFlags & 1))
      {
        frame_slot = frame_counter & 0xFF;
        if (gRecords->e == 2)
        {
          if (gRaceFlags & 2)
          {
            goto block_35;
          }
        }
      }
      else
      {
        block_35:
        frame_counter += 1;
        frame_slot = frame_counter & 0xFF;
      }
      if (((frame_counter & 0xFF) == 8) && (!(gRaceFlags & 8)))
      {
        gRaceFlags &= ~1;
        gRaceFlags &= ~2;
        MusSetMasterVolume(3, (s32) ((*((f32 *) track_ptr)) * 32767.0f));
        voice_key = *((u8 *) (((char *) track_ptr) + (-0x10)));
        *((s32 *) (((char *) track_ptr) + 0xC)) = 0;
        if (voice_key != 0xFF)
        {
          voiceSetVolumeByKey(gSoundState + (voice_key * 0xC), 0);
        }
        gRaceFlags |= 8;
        frame_counter = 0;
        start_track_voices(D_800C7950);
        func_80086DE8((s32) ((*((f32 *) (((char *) track_ptr) + 8))) * 112.0f));
      }
      sceneStreamInitAndSwap();
      taskRecvMsg(task_main);
      osGetTime();
      timingRecordSample();
      streamProcessList();
      osSetThreadPri(D_800B0AE0, 6);
      tickFrameCounters();
      if ((*((u8 *) (((char *) gRaceCtx) + 0x384))) == 0)
      {
        gCamera = findObjectById(1);
        stream_release_head_entry();
        if ((*((u8 *) (((char *) gRaceCtx) + 0x384))) == 0)
        {
          updateCameraDistances();
        }
      }
      activateCameraAndClearZ();
      timingSampleRecord();
      race_draw_views();
      timingRecordSample();
      cameraSetupFromRecord();
      if ((*((u8 *) (((char *) gRaceCtx) + 0x384))) == 0)
      {
        race_update_cars_gated();
        if (((u32) ((*((u16 *) (((char *) gEntList) + 4))) - 3)) < 2U)
        {
          updateRaceViewCameras();
        }
      }
      race_tick_voices_and_spawns();
      timingSampleRecord();
      gCamera = view_obj = findObjectById(car_index + 4);
      view_gfx_setup(((struct { u8 pad[0x178]; s32 x; } *) view_obj)->x);
      view_set_rect(*((s32 *) (((char *) gCamera) + 0x178)), gSceneSlot0);
      hud_entry_a = list_find_node((void **)(gCamera + 0x28), (u8 *)(&D_800A3FB8));
      if (hud_entry_a != NULL)
      {
        (*((s32 (**)(s32)) (((char *) hud_entry_a) + 0x14)))(*((s32 *) (((char *) hud_entry_a) + 0x10)));
      }
      hud_entry_b = list_find_node((void **)(gCamera + 0x28), (u8 *)(&D_800A3FC0));
      if (hud_entry_b != NULL)
      {
        (*((s32 (**)(s32)) (((char *) hud_entry_b) + 0x14)))(*((s32 *) (((char *) hud_entry_b) + 0x10)));
      }
      hud_draw_air_stats();
      racePauseInputUpdate();
      race_check_finish();
      timingRecordSample();
      if (D_800C35C0 != 0)
      {
        do
        {
          taskRecvMsg(task_render);
          wait_count = D_800C35C0 - 1;
          D_800C35C0 = wait_count;
        }
        while (wait_count != 0);
      }
      if (gRecords->flags & 4)
      {
        raceFrameHook(input_get_buttons(0));
      }
      if ((*((u16 *) (((char *) gEntList) + 4))) == 0)
      {
        updateRaceViewCameras();
      }
      restoreRecordBlockFromState();
      if (gPendingSelectAction != 0)
      {
        raceRunPendingSelectAction();
      }
      timingSampleRecord();
      focus_obj = findObjectById(car_index + 4);
      gCamera = focus_obj;
      if (gRecords->flags & 2)
      {
        hud_build_dl(((struct { u8 pad[0x178]; s32 x; } *) focus_obj)->x);
      }
      osGetTime();
      gTimerStarted = 1;
      if (gIntroTimerStep != 3)
      {
        if (getCurrentEntryAdjustedTime() < 0x78)
        {
          taskRecvMsg(task_timer);
        }
        if ((getCurrentEntryAdjustedTime() >= 0xC9) && (((u32) (gRecords->mode - 7)) >= 2U))
        {
          timer_tick = D_800C3630 + 1;
          D_800C3630 = timer_tick;
          if (((u32) (timer_tick & 0xFFFF)) >= 2U)
          {
            D_800B5B50 = 1;
            D_800C3630 = 0U;
          }
        }
      }
      else
        if (getCurrentEntryAdjustedTime() < 0xC8)
      {
        taskRecvMsg(task_timer);
      }
    }
    while (D_800C8120 != 0);
  }
  updateRaceState();
  orderEntryRelease(task_render);
  orderEntryRelease(task_main);
  orderEntryRelease(task_timer);
  D_800C8048 = (s32 *) gTimerCallback;
  gameShutdownSubsystems();
}
