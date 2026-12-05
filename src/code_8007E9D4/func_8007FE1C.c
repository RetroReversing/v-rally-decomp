#include "common.h"

extern void *osRecvMesg(void *, void **, s32);
extern void msg_list_send_all(void *, void **);
extern void *orderWaitMessage(s32, s32);
extern void osSpTaskLoad(void *);
extern void osSpTaskStartGo(void *);
extern void osSendMesg(void *, void *, s32);
extern u8 gOrderState[];
extern u8 D_800B4568[];
extern u8 stream_state[];

/* Task loop: waits on the request queue for the next task, runs its handler from the
 * handler table, starts it on the RSP, then waits for completion and sends it on. */
void rspTaskLoop(void *queue) {
    void *task;
    void *msg;
    u8 *taskState;
    u8 *handlerTable;
    u8 *ucodeBase;

    msg = NULL;
    taskState = gOrderState + 0x1D10;
    handlerTable = stream_state + 0x7D8A;
    ucodeBase = D_800B4568;
    for (;;) {
        osRecvMesg(queue + 0x14, &task, 1);
        if (*(void **)(taskState + 0x55C) != NULL) {
            *(void **)(taskState + 0x560) = task;
            osRecvMesg(taskState + 0x10, &msg, 1);
            *(void **)(taskState + 0x560) = NULL;
        }
        msg_list_send_all(queue, &task);
        ((void (*)(void *))*(void **)(handlerTable + *(u16 *)(queue + 0xE) * 4))(task);
        *(void **)(taskState + 0x558) = task;
        *(u8 **)((u8 *)task + 0x40) = ucodeBase;
        osSpTaskLoad(task);
        osSpTaskStartGo(task);
        msg = orderWaitMessage(0x22, 2);
        ((void (*)(void *))*(void **)(handlerTable + 0x90))(task);
        *(void **)(taskState + 0x558) = NULL;
        msg = orderWaitMessage(0x22, 3);
        ((void (*)(void))*(void **)(handlerTable + 0x94))();
        osSendMesg(*(void **)((u8 *)task + 0x40), *(void **)((u8 *)task + 0x44), 0);
    }
}
