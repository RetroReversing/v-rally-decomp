#include "common.h"

extern char stream_state[];

/* Walks the node list at *nodeList. Each node with flag bit 1 runs its hook at +0x30 and, unless flag bit 2 is also
 * set, sends its parameters (+0x10..+0x24, u16 at +0x1C) through its handler at +0x2C, using the device word at
 * stream_state+0x7CD6 -> +0x178. */
void dispatchNodeList(void **nodeList) {
    s32 (*nodeHook)(void *);
    s32 (*nodeSend)(s32, s32, s32, s32, s32, u16);
    void *node, *nextNode, *device;
    node = *nodeList;
    device = *(void **)(stream_state + 0x7CD6);
    if (node == NULL) return;
    do {
        nextNode = *(void **)((u8 *)node + 4);
        if (*(s32 *)((u8 *)node + 0xC) & 1) {
            nodeHook = *(s32 (**)(void *))((u8 *)node + 0x30);
            if (nodeHook != NULL) nodeHook(node);
            if ((*(s32 *)((u8 *)node + 0xC) & 2) == 0) {
                (*(s32 (**)(s32, s32, s32, s32, s32, u16))((u8 *)node + 0x2C))(*(s32 *)((u8 *)device + 0x178), *(s32 *)((u8 *)node + 0x24),
                     *(s32 *)((u8 *)node + 0x10), *(s32 *)((u8 *)node + 0x14),
                     *(s32 *)((u8 *)node + 0x20), (u32)*(u16 *)((u8 *)node + 0x1C));
            }
        }
        node = nextNode;
    } while (node);
}
