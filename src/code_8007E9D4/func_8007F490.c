#include "common.h"

extern char stream_state[];
s32 osRecvMesg();

/* Message-loop thread body: waits on the message queue at +0x14, then jumps to the handler indexed by the message's word at +0xE (table at stream_state+0x7D8A). Never returns. */
/* Message-loop thread body: waits on the queue at thread+0x14, then calls the handler indexed by the message code at +0xE (table at stream_state+0x7D8A). Never returns. */ void messageLoopThread(void *thread)
{
  s32 msgWord;
  void (*handler)();
 do { } while (0);
  osRecvMesg(((char *) thread) + 0x14, &msgWord, 1);
  handler = *((void (**)()) ((stream_state + 0x7D8A) + ((*((u16 *) (((char *) thread) + 0xE))) * 4)));
  handler();
  while (1)
  {
  }
}
