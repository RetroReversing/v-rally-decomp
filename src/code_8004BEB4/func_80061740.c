#include "common.h"

typedef struct {s32 w[8];} T8; typedef struct {u8 pad[0x2E];u8 x;} Obj;
extern T8 D_800A55C4; extern Obj *gRecords;
extern void stream_free_all_blocks(); extern s32 classifyStreamCode(void*); extern void resolvePath(s32); extern void streamAddTexturePack(void*);
typedef struct { u32 w[160]; } Args;
/* Loads the entry table in block: each 14-byte entry's tag picks a path id, which is resolved
 * and pushed to the list. Clears the header lock flag while it runs. */
/* Loads the entry table in a stream block: each 14-byte entry's tag picks a path id, which is resolved and pushed to the list. Clears the header lock flag while it runs. */ void loadStreamEntryTable(Args streamBlock) {
T8 pathIds; u8 savedLockFlag; u8 entryCount; s32 entryIdx; void *entryPtr; u8 *blockHdr;
blockHdr=(u8*)&streamBlock+4;
pathIds=D_800A55C4;
savedLockFlag=gRecords->x; gRecords->x=0;
stream_free_all_blocks();
if (!(entryCount = blockHdr[17])) entryIdx=0; else entryIdx=0;
if (entryCount) do {
entryPtr = (char *)((u8*)&streamBlock); entryPtr += (s32)(0x24C+(entryIdx&255)*14);
resolvePath(pathIds.w[classifyStreamCode(entryPtr)&255]);
streamAddTexturePack(entryPtr); entryIdx++;
} while ((u32)(entryIdx&255) < (u32)entryCount);
gRecords->x=savedLockFlag;
}
