#include "common.h"

typedef struct {
    u16 type;
    u8 status;
    u8 errno;
} ContStat;

typedef struct {
    s32 port;
    s32 state;
    volatile s32 unk8;
    u8 pad[0xC];
} RmbState;

typedef struct {
    s32 unk0;
    s32 count;
    u8 pad8[4];
    ContStat stat[4];
    u8 pad1C[0x170];
    u8 pfs[4][0x68];
    RmbState rmb[4];
    RmbState *list[4];
} PakCtx;

extern PakCtx *gControllerInputContext;
extern u8 gOrderState[];
void motor_pak_reset(s32 arg0, s32 arg1);
s32 osPfsIsPlug(void *queue, u8 *pattern);
s32 osMotorInit(void *queue, void *pfs, s32 channel);
s32 osPfsInitPak(void *queue, void *pfs, s32 channel);

/* Sets up the rumble/memory pak state for one controller port. A port that is connected
 * and reports a pak gets state 1 (rumble pak), 2 (memory pak) or 3 (no usable pak). */
void contInitPakForPort(s32 port, u8 connectedMask) {
    u8 plugMask = 0;
    PakCtx *pak = gControllerInputContext;
    void *pfsQueue;

    pak->rmb[port].state = 0;
    if (!((connectedMask >> port) & 1))
        return;
    pak->list[pak->count] = &pak->rmb[port];
    pak->rmb[port].port = port;
    if (!(pak->stat[port].type & 4))
        return;
    if (!(pak->stat[port].status & 1))
        return;
    pfsQueue = gOrderState + 0x5A38;
    osPfsIsPlug(pfsQueue, &plugMask);
    if (!((plugMask >> port) & 1))
        return;
    if (osMotorInit(pfsQueue, gControllerInputContext->pfs[port], port) == 0) {
        motor_pak_reset(port, 0);
        gControllerInputContext->rmb[port].state = 1;
        gControllerInputContext->rmb[port].unk8 = 0;
        return;
    }
    if (osPfsInitPak(pfsQueue, gControllerInputContext->pfs[port], port) == 0) {
        gControllerInputContext->rmb[port].state = 2;
        return;
    }
    gControllerInputContext->rmb[port].state = 3;
}
