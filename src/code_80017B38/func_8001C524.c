#include "common.h"

extern void *gMirrorListHead;
extern s32 gCarList;
extern char gOrderState[];
extern char stream_state[];
s32 routeSetCarPosition();
s32 obj_run_stages();
s32 objSetEulerTransform();
s32 StreamListClaimAny();
s32 claimLowestFreeSlot();
s32 mat3_mul_vec3_q12();

/* Copies the car's two 3-word position/velocity blocks, refreshes the physics state, then runs the car's update step. */
void carSyncPhysicsAndUpdate(void *car) {
    s32 posVec[3];
    s32 velVec[3];
    u32 i;
    void *mirror;
    void *ctrlState;
    s32 claimed;

    mirror = gMirrorListHead;
    i = 0;
    do {
        posVec[i] = *(s32 *)((char *)car + 0x90 + i * 0x4C);
        i++;
    } while (i < 3U);
    i = 0;
    do {
        velVec[i] = *(s32 *)((char *)car + 0x174 + i * 0x4C);
        i++;
    } while (i < 3U);
    if (*(s32 *)((char *)car + 0x258) == 0) {
        mat3_mul_vec3_q12((char *)mirror + 0x10, posVec, posVec);
        velVec[0] = *(s16 *)((char *)mirror + 0x14);
        claimed = routeSetCarPosition(posVec, mirror);
        velVec[1] = claimed;
        velVec[2] = *(s16 *)((char *)mirror + 0x20);
    }
    ctrlState = *(void **)(stream_state + 0x32F2);
    if ((((*(u16 *)((char *)ctrlState + 0x1E) != 0) & (*(u16 *)((char *)ctrlState + 0x1E) < 5)) || *(u16 *)((char *)ctrlState + 0x1E) == 5) && *(u16 *)((char *)ctrlState + 0x22) != 0 || *(u16 *)(*(char **)(stream_state + 0x32F2) + 0x1E) == 8) {
        claimed = claimLowestFreeSlot(gCarList, ctrlState);
    } else {
        claimed = StreamListClaimAny(gCarList, ctrlState);
    }
    if (claimed != 0) {
        objSetEulerTransform(claimed, posVec, velVec);
        obj_run_stages(claimed);
    }
}
