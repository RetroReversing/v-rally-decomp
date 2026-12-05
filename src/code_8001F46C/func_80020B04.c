#include "common.h"

extern void *sResumeCarNode;
extern char gOrderState[];
extern char stream_state[];

void car_dispatch_cmd(void *, s32, void *, s32);
s32 packBytes4(u8, u8, u8, s8);
void recordCarSample(s32);
void updateStreamPlayFlags(void);
s32 trackGridPointHeading(void *, void *, s32, s32);
void objSetEulerMatrix(void *, void *, void *);
void carResetState(void *);

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Quad20B04;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Tri20B04;

/* Walks the active car list from the head (or from sResumeCarNode when a previous pass stopped
 * early), runs each car's update and feeds its state bytes to the sound/effects code. Stops
 * early and saves the current car if the check flag is set. */
void carListUpdate(void **listHead) {
    void *node;
    s32 hiMask;
    void *payload;
    u8 *data;
    s32 hi;
    void *state;
    Quad20B04 rect;
    Tri20B04 tri;
    s32 kind;
    u16 flagWord;

    node = *listHead;
    if (sResumeCarNode != NULL) {
        node = sResumeCarNode;
    }
    if (node != NULL) {
        hiMask = 0xFFFF0000;
        do {
            payload = *(void **)((char *)node + 0x48);
            sResumeCarNode = NULL;
            data = (u8 *)payload + 4;
            car_dispatch_cmd(node, *(s32 *)payload, data, *(s32 *)((char *)payload + 0x20));
            if ((*(s32 *)((char *)*(void **)(gOrderState + 0x73F0) + 8) & 1) != 0) {
                sResumeCarNode = node;
                return;
            }
            kind = *(s32 *)((char *)*(void **)((char *)node + 0x48) + 0x20);
            if ((kind == 0) || (kind == 9)) {
                flagWord = *(u16 *)((char *)*(void **)(stream_state + 0x32F2) + 0x1E);
                if (flagWord != 0) {
                    u8 byte8 = data[4];
                    u8 byte9 = data[5];
                    s32 nodeFlags = *(s32 *)((char *)node + 0x14);
                    s8 sByte0 = (s8)data[0];
                    u8 byte1 = data[1];
                    if ((nodeFlags & 0x10) == 0) {
                        recordCarSample(packBytes4(byte1, byte8, byte9, sByte0));
                    }
                } else {
                    recordCarSample(packBytes4(data[1], data[4], data[5], (s8)data[0]));
                }
            }
            state = *(void **)((char *)node + 0x54);
            {
                s32 w = *(s32 *)((char *)state + 0x20);
                hi = w >> 16;
                if (hi != 0) {
                    *(s32 *)((char *)state + 0x20) = w + hiMask;
                }
            }
            if (hi == 1) {
                updateStreamPlayFlags();
            }
            if ((data[1] & 0x80) != 0) {
                {
                    void *p = *(void **)((char *)node + 0x54);
                    s32 w = *(s32 *)((char *)p + 0x20);
                    if ((w & 0xFFFF) != 0) {
                        *(s32 *)((char *)p + 0x20) = w - 1;
                    if (*(u16 *)((char *)*(void **)((char *)node + 0x54) + 0x22) != 0) {
                            goto join20;
                        }
                        if (hi != 0) {
                            goto join20;
                        }
                        if (1) {
                        {
                            void *p8c = *(void **)((char *)node + 0x8C);
                            void *p60 = *(void **)((char *)node + 0x60);
                            void *a1v = *(void **)((char *)p8c + 0x28);
                            s32 a3v = *(s32 *)((char *)p60 + 0x28);
                            tri.a = 0;
                            tri.b = trackGridPointHeading(&rect, a1v, 0, (s16)a3v);
                        }
                        tri.c = 0;
                        rect.b -= 0x5A;
                        objSetEulerMatrix(node, &rect, &tri);
                        carResetState(node);
                        *(s32 *)((char *)*(void **)((char *)node + 0x54) + 0x20) = 0x320000;
                        *(s32 *)((char *)node + 0x14) |= 0x40;
                    }
                }
            }
            } else {
                state = *(void **)((char *)node + 0x54);
                *(s32 *)((char *)state + 0x20) &= hiMask;
                state = *(void **)((char *)node + 0x54);
                *(s32 *)((char *)state + 0x20) |= 0x14;
            }
            join20:
            *(s32 *)((char *)*(void **)((char *)node + 0x48) + 0x14) = (s8)data[0];
            *(s32 *)((char *)*(void **)((char *)node + 0x48) + 0x1C) = data[3];
            *(s32 *)((char *)*(void **)((char *)node + 0x48) + 0xC) = data[4];
            *(s32 *)((char *)*(void **)((char *)node + 0x48) + 0x10) = data[5];
            *(s32 *)((char *)*(void **)((char *)node + 0x48) + 0x18) = 0;
            node = *(void **)((char *)node + 4);
        } while (node != NULL);
    }
}
