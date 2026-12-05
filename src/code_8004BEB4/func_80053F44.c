#include "common.h"

typedef struct RoomEntry {
    u8 pad0[6];
    u8 name[6];
    u8 type;
    u8 padD[64 - 0xD];
} RoomEntry;

typedef struct RoomInfo {
    u8 pad0[0x14];
    u16 count;
    u8 pad16[0x2C - 0x16];
    RoomEntry entries[10];
    u8 pad2AC[0x2C4 - 0x2AC];
} RoomInfo;

typedef struct PlayerName {
    u8 name[0x28];
} PlayerName;
typedef struct GameRecords {
    u8 pad0[0x44];
    PlayerName players[5];
} GameRecords;

typedef struct Score {
    u8 v[5];
} Score;

extern u16 gRoomCount;
extern RoomInfo *gRoomTable;
extern GameRecords *gRecords;
extern Score gPlayerScores[];
s32 strCmp(u8 *, u8 *);

/* For every room in gRoomTable and every entry of type 1 in it, finds the player whose
   name matches the entry (search stops at index 4) and adds 2 points to that player's
   score and to the total in slot 4. */
/* For every room and every type-1 entry in it, finds the matching player (searching the first four) and adds 2 points to that player and to the total in slot 4. */ void tallyRoomPlayerPoints(void)
{
    u8 roomIdx;
    u8 entryIdx;
    u8 playerIdx;
    RoomInfo *room = gRoomTable;

    for (roomIdx = 0; roomIdx < gRoomCount; room++, roomIdx++) {
        for (entryIdx = 0; entryIdx < room->count; entryIdx++) {
            if (room->entries[entryIdx].type == 1) {
                playerIdx = 0;
                while (strCmp(gRecords->players[playerIdx].name, room->entries[entryIdx].name) != 0 && playerIdx < 4) {
                    playerIdx++;
                }
                gPlayerScores[playerIdx].v[0] += 2;
                gPlayerScores[4].v[0] += 2;
            }
        }
    }
}
