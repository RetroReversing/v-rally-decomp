#include "common.h"

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
extern unsigned char D_800C355B;
extern float gSpeedAccum;
extern float D_800C35D8;
/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 order_stream_init();
s32 videoInstallBlankHandler();
s32 order_recv_msg();
s32 cacheHeapFreeSizes();
s32 race_session_run();
s32 timing_ring_push();
s32 stream_state_init();
s32 streamOpenPath();
s32 stream_alloc_buffer();
s32 initAudioIfNeeded();
s32 setSoundEntryTable();
s32 resetOrderAndStreamState();
s32 gameLoadIniTables();
s32 clearRaceData();
s32 stream_clear_table();
s32 initOrderState();
s32 workSlotsInitAll();
s32 runResultsScreen();
s32 reconcileRecordOrder();
s32 initSaveData();
s32 poolAlloc();
s32 heapQueryFreeSize();
s32 stream_start_check();
s32 dmaThreadStart();
s32 resetAndBuildEntryTable();
s32 contInitAll();
s32 pad_port_disconnected();
s32 start_track_voices();
s32 voicesSetIdleParams();
s32 voicesMarkActive();
s32 MusSetMasterVolume(s32, s32);                /* extern */
s32 voicesSetIdleValue();
s32 gameResetCounters();
s32 memset();
extern char D_15DB10[];
extern s32 *gPrevStreamHandler;
extern s32 gSceneHeapBlock;
extern s32 gRaceFlags;
extern char D_800A3F60[];
extern char D_800A3F6C[];
extern char D_800A3F74[];
extern char D_800A3F80[];
extern char D_800A3F90[];
extern char gGameState[];
extern char gOrderState[];
extern char stream_state[];
extern char D_BB9470[];
extern s32 clear_game_paused_flag;
extern s32 stream_call_prev_handler;

extern s32 D_800B0BD0;
extern u8 gPadCount;
extern s32 gRaceState;
extern void * gRecords;
extern s32 D_800C7828;
extern s32 D_800C8124;
extern s32 D_800C837C;
extern u8 D_800C6F18[];
extern u8 D_800C7950[];
extern u8 D_800B7080[];
extern u8 D_800D03D0[];

/* Boot-time setup and main loop: clears the work area, installs the two
 * callbacks, initialises the subsystems, then loops forever servicing the
 * menu, music volume and the screen-state handlers once per frame. */
void game_main(void) {
    s32 *prevHandler;
    s32 ch;
    s32 i;
    void *menuSub;
    s32 screen;

    memset((u8 *)gGameState + 0x6C0C, 0, 0x460);
    *(s32 * *)(stream_state + 0x7DFE) = &clear_game_paused_flag;
    i = 0;
    stream_start_check();
    prevHandler = *(s32 * *)(stream_state + 0x7DDE);
    *(s32 * *)(stream_state + 0x7DDE) = &stream_call_prev_handler;
    gPrevStreamHandler = prevHandler;
    stream_alloc_buffer();
    dmaThreadStart();
    initAudioIfNeeded();
    resetAndBuildEntryTable(&D_15DB10, (u8 *)&D_BB9470 - (u8 *)&D_15DB10, 1);
    stream_clear_table();
    resetOrderAndStreamState();
    gameLoadIniTables();
    stream_state_init();
    order_stream_init();
    gSceneHeapBlock = poolAlloc(3, 0x54C70);
    videoInstallBlankHandler();
    contInitAll();
    initSaveData();
    setSoundEntryTable(D_800C355B);
    clearRaceData();
    timing_ring_push();
    D_800B0BD0 = 0;
    D_800C837C = 0;
    D_800C7828 = 0;
    D_800C8124 = 0;
    M2C_FIELD(gRecords, u16 *, 0x1E) = 7U;
    M2C_FIELD(gRecords, s16 *, 0x20) = 0;
    M2C_FIELD(gRecords, s16 *, 0x22) = 0;
    initOrderState();
    gRaceState = 5;
    workSlotsInitAll();
    reconcileRecordOrder();
    gPadCount = 0U;
    do {
        ch = i & 0xFF;
        if ((ch == gPadCount) && (pad_port_disconnected(ch) != 0)) {
            gPadCount = (u8) (gPadCount + 1);
        }
        i += 1;
    } while ((u32) (i & 0xFF) < 2U);
    menuSub = (u8 *)gOrderState + 0x5558;
    streamOpenPath(menuSub, &D_800A3F60);
    start_track_voices(menuSub);
    voicesSetIdleValue((s32) (gSpeedAccum * 80.0f));
    screen = 7;
loop_6:
    voicesMarkActive();
    gameResetCounters();
    do { MusSetMasterVolume(3, (s32) (32767.0f * D_800C35D8)); } while (0);
    runResultsScreen();
    if (M2C_FIELD(gRecords, u16 *, 0x1E) == screen) {
        gRaceFlags &= ~0x80;
    } else {
        voicesSetIdleParams(1);
    }
    gRaceFlags &= ~0x40;
    order_recv_msg();
    streamOpenPath(D_800B7080, &D_800A3F6C);
    streamOpenPath(D_800C6F18, &D_800A3F74);
    streamOpenPath(D_800D03D0, &D_800A3F80);
    streamOpenPath(D_800C7950, &D_800A3F90);
    race_session_run();
    if (D_800C7828 == 0) {
        D_800C7828 = heapQueryFreeSize(2);
    }
    if (D_800C8124 == 0) {
        D_800C8124 = heapQueryFreeSize(1);
    }
    cacheHeapFreeSizes();
    goto loop_6;
}
