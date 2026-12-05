#include "common.h"

s32 heapFreeBlock();
s32 listUnlinkFree();
extern void *callbackListHead;

/* Drains the callback list at callbackListHead: runs each node's callback at +0xC,
 * then unlinks and frees the node, until the head's next pointer (+4) is NULL. */
void drainCallbackList(void)
{
  s32 (*callback)();
  void *nodeArg;
  void *headArg;
  void *node;
  void *head;
  head = callbackListHead;
  if ((*((s32 (**)()) (((char *) head) + 4))) != NULL)
  {
    do
    {
      node = *((void **) (((char *) head) + 4));
      callback = *((s32 (**)()) (((char *) node) + 0xC));
      callback();
      headArg = callbackListHead;
      nodeArg = node;
      listUnlinkFree(nodeArg, headArg);
      head = callbackListHead;
    }
    while ((*((s32 (**)()) (((char *) head) + 4))) != NULL);
  }
}
