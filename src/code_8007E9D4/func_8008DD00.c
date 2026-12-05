#include "common.h"

/* RSP task descriptor, as in libultra's OSTask. */
#ifdef PORT
typedef struct {u32 type,flags; unsigned long boot; u32 bootSize; unsigned long ucode; u32 ucodeSize; unsigned long data; u32 dataSize; unsigned long stack; u32 stackSize; unsigned long output; unsigned long outputSize; unsigned long input; u32 inputSize; unsigned long yield; u32 yieldSize;} OSTask;
#else
typedef struct {u32 type,flags,boot,bootSize,ucode,ucodeSize,data,dataSize,stack,stackSize,output,outputSize,input,inputSize,yield,yieldSize;} OSTask;
#endif
extern OSTask gRspTask;
void __osCopyBytes(void *,void *,s32);
u32 osVirtualToPhysical(void *);
void osWritebackDCache(void *,s32);
void sp_status_write(s32);
s32 rsp_set_pc_if_halted(s32);
s32 sp_dma_start(s32,s32,void *,s32);
s32 sp_status_busy(void);

/* Loads an RSP task. Copies taskSrc into the global task gRspTask (64 bytes), turns its pointers
 * into physical addresses, and points data/yield at the yield buffer when flag bit 0 is set.
 * Then it resets the RSP, DMAs the ucode and data, and DMAs the boot code. */
void osSpTaskLoad(OSTask *taskSrc) {
OSTask *rspTask=&gRspTask;
#ifdef PORT
__osCopyBytes(taskSrc,rspTask,sizeof(OSTask));
#else
__osCopyBytes(taskSrc,rspTask,64);
#endif
if (gRspTask.ucode) {
gRspTask.ucode=osVirtualToPhysical((void *)gRspTask.ucode);
}
if (gRspTask.data) {
gRspTask.data=osVirtualToPhysical((void *)gRspTask.data);
}
if (gRspTask.stack) {
gRspTask.stack=osVirtualToPhysical((void *)gRspTask.stack);
}
if (gRspTask.output) {
gRspTask.output=osVirtualToPhysical((void *)gRspTask.output);
}
if (gRspTask.outputSize) {
gRspTask.outputSize=osVirtualToPhysical((void *)gRspTask.outputSize);
}
if (gRspTask.input) {
gRspTask.input=osVirtualToPhysical((void *)gRspTask.input);
}
if (gRspTask.yield) {
gRspTask.yield=osVirtualToPhysical((void *)gRspTask.yield);
}
if(gRspTask.flags&1) {
gRspTask.data=gRspTask.yield;
gRspTask.dataSize=gRspTask.yieldSize;
taskSrc->flags&=~1;
if(gRspTask.flags&4) {
gRspTask.ucode=*(u32 *)((taskSrc->yield+0xBFC)|0xA0000000);
}
}
osWritebackDCache(rspTask,64);
sp_status_write(0x2B00);
do {}while(rsp_set_pc_if_halted(0x04001000)==-1);
do {}while(sp_dma_start(1,0x04000FC0,rspTask,64)==-1);
do {}while(sp_status_busy()!=0);
do {}while(sp_dma_start(1,0x04001000,(void *)rspTask->boot,rspTask->bootSize)==-1);
}
