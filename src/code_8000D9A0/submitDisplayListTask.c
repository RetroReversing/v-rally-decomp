#include "common.h"

extern u8 D_80001D10[], D_80001DE0[];
extern s32 D_8009B6F0[], D_8009B6F4[];
extern u8 D_800C83D0[], D_800D03D0[];
extern u8 stream_state[];
void orderSendMsgToSlot(s32, s32, void *);
void osWritebackDCacheAll(void);

/* The OSTask as libultra lays it out (RSP task header). */
typedef struct {
    u32 type, flags;
    u8 *ucode_boot;
    u32 ucode_boot_size;
    s32 ucode, ucode_size, ucode_data, ucode_data_size;
    s32 dram_stack, dram_stack_size;
    u8 *output_buff, *output_buff_size;
    s32 data_ptr;
    s32 data_size;
    u8 *yield_data_ptr;
    s32 yield_data_size;
    u8 pad40[4];
    s32 unk44;
    s16 unk48;
    s16 unk4A;
} Task;

typedef struct { u32 w0, w1; } G;

/* Graphics context: display-list cursor and bounds, the task header and the
 * ucode mode (selects the ucode pair from the tables). */
typedef struct {
    u8 pad0[0xC];
    G *dl_end;
    G *dl_start;
    G *dl;
    u8 pad18[0x1C - 0x18];
    u16 mode;
    u8 pad1E[2];
    Task task;
    u8 pad6C[0x70 - 0x6C];
    u32 f70;
    u32 f74;
    u8 pad78[2];
    u16 f7A;
} Ctx;

/* Ends the display list with two end-of-list commands, fills the task header
 * for the ucode picked by gfx->mode, writes back the data cache and submits it. */
void submitDisplayListTask(Ctx *gfx)
{
    G *dlEnd;
    Task *task;
#ifdef PORT
    uintptr_t dlStart;
#else
    s32 dlStart;
#endif
    s32 dataSize;

    gfx->task.unk44 = 0;
    { G *_g = gfx->dl++; _g->w0 = 0xE9000000; _g->w1 = 0; }
    { G *_g = gfx->dl++; _g->w0 = 0xDF000000; _g->w1 = 0; }
    task = &gfx->task;
    if ((u8 *)gfx->dl > (u8 *)gfx->dl_end) for (;;);
    if (gfx->f74 < gfx->f70 + (gfx->f7A << 4)) for (;;);
    dlEnd = gfx->dl;
#ifdef PORT
    dlStart = (uintptr_t)gfx->dl_start;
#else
    dlStart = (s32)gfx->dl_start;
#endif
    task->type = 1;
    task->flags = 6;
#ifdef PORT
    dataSize = (s32)((uintptr_t)dlEnd - dlStart);
#else
    dataSize = (s32)dlEnd - dlStart;
#endif
    dataSize >>= 3;
    dataSize <<= 3;
    task->ucode_boot = D_80001D10;
    task->ucode_boot_size = D_80001DE0 - D_80001D10;
    task->data_ptr = dlStart;
    task->data_size = dataSize;
    task->ucode = D_8009B6F0[gfx->mode * 2];
    task->ucode_data = D_8009B6F4[gfx->mode * 2];
    task->ucode_size = 0x1000;
    task->ucode_data_size = 0x800;
    task->output_buff = D_800C83D0;
    task->output_buff_size = D_800D03D0;
    task->yield_data_ptr = stream_state + 0x5E32;
    task->dram_stack = 0;
    task->dram_stack_size = 0;
    task->yield_data_size = 0xC00;
    switch (gfx->mode) {
    case 0: case 1: case 2: case 3: case 4:
        task->unk48 = 1;
        task->unk4A = -10;
        break;
    case 5:
        task->unk48 = 2;
        task->unk4A = 10;
        break;
    }
    osWritebackDCacheAll();
    orderSendMsgToSlot(9, 1, task);
}
