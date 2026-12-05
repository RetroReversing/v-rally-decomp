#include "common.h"

extern int gFrameCounter;
extern int D_800B4144;
extern int D_800C7308;
extern int D_800B56C0;
s32 videoInit();
s32 taskOpen();
s32 create_thread_on_ctx();
extern s32 gPendingStreamObj;
extern s32 *gPrevVideoHandler;
extern char gOrderState[];
extern char stream_state[];
extern s32 *D_800C80C0;
extern s32 video_blank_on_exit;
extern s32 displayLoop;

/* Installs video_blank_on_exit as the active handler, keeping the previous one in gPrevVideoHandler.
 * When the init check (videoInit) passes, it resets gFrameCounter and creates the two
 * handles D_800B4144 and D_800C7308, plus D_800B56C0 for &displayLoop. Returns 1 when
 * the check passed and gPendingStreamObj is set, else 0. */
/* Installs video_blank_on_exit as the active video handler, keeping the previous one in gPrevVideoHandler. When the init check passes, it resets gFrameCounter and creates the task and display-loop threads. Returns 1 when the check passed and gPendingStreamObj is set. */ s32 videoInstallBlankHandler(void)
{
  s32 *prevVideoHandler;
  s32 displayTaskHandle;
  s32 initOk;
  s32 ready;
  prevVideoHandler = D_800C80C0;
  D_800C80C0 = (s32 *) &video_blank_on_exit;
  gPrevVideoHandler = prevVideoHandler;
  initOk = videoInit() & 0xFF;
  if (initOk != 0)
  {
    gFrameCounter = 0;
    D_800B4144 = taskOpen(4, 0, 1);
    displayTaskHandle = taskOpen(6, 0, 1);
    D_800C7308 = displayTaskHandle;
    D_800B56C0 = create_thread_on_ctx(&displayLoop, 0x400, 0x74, displayTaskHandle);
  }
  ready = 0;
  if (initOk != 0)
  {
    ready = gPendingStreamObj != 0;
  }
  return ready;
}
