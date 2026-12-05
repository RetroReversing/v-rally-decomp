#include "common.h"

extern void streamAddTexturePack(void *);
extern void stream_free_all_blocks(void);
extern s32 classifyStreamCode(void *);
extern void resolvePath(void *);
extern void appendString(void *, void *);
extern void *memset(void *, int, u32);
extern u8 aTexPackDir[];
extern u8 D_800A564C[];
extern u8 D_800A5654[];
extern u8 D_800A565C[];
extern u8 *D_800A14E4[];
extern u8 gOrderState[];
extern u8 *gRecords;
extern u8 *gRoomTable[];

/* Resolves the current path, then builds a 12-byte name from three fixed strings and the
 * index looked up from the record table, and passes the name and two more strings on. */
/* Resolves the texture pack path, then builds a 12-byte pack name from fixed strings and the index looked up from the record table, and queues the pack names for loading. */ void loadRoomTexturePacks(void *scene, void *base) {
    u8 nameBuf[12];
    u8 *recPtr;
    u32 nameIdx;
    resolvePath(aTexPackDir);
    stream_free_all_blocks();
    streamAddTexturePack(gOrderState + 0x130C + gRecords[0x2E] * 28);
    recPtr = gRecords;
    nameIdx = classifyStreamCode(gRoomTable[*(u16 *)(recPtr + 0x1E)] + *(u16 *)(recPtr + 0x20) * 0x2C4 + (*(u16 *)(recPtr + 0x22) * 14 + 0x24C));
    memset(nameBuf, 0, 12);
    appendString(nameBuf, D_800A564C);
    appendString(nameBuf, D_800A14E4[nameIdx & 0xFF]);
    appendString(nameBuf, D_800A5654);
    streamAddTexturePack(nameBuf);
    streamAddTexturePack(D_800A565C);
}
