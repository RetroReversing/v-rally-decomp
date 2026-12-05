#include "common.h"

/* identical to func_8008A480 in V-RALLY (matched), with its names changed by decompdecomp */
/* identical to waitSaveTaskReply in V-RALLY (matched), with its names changed by decompdecomp */

s32 taskOpen();
s32 orderEntryRelease();
s32 taskRecvMsg();
extern void *gControllerInputContext;
/* Opens save task 4 with eight message slots, sets bit 0 of the controller flags at +0x39C, waits for one reply, then releases the task. */ void waitSaveTaskReply(void)
{
  s32 taskArg;
  s32 task;
  int flags;
  task = taskOpen(4, 0, 8);
  taskArg = task;
  flags = (*((u8 *) (((char *) gControllerInputContext) + 0x39C))) | 1;
  *((u8 *) (((char *) gControllerInputContext) + 0x39C)) = flags;
  taskRecvMsg(taskArg, flags);
  orderEntryRelease(task);
}
