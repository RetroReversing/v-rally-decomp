#include "common.h"

typedef struct {
    u8 pad0[6];
    u8 name[6];
    u8 active;
    u8 pad0D[0x40 - 0x0D];
} Item;

typedef struct {
    u8 pad0[0x14];
    u16 count;
    u8 pad16[0x2C - 0x16];
    Item items[1];
} Group;

typedef struct {
    u8 name[40];
} Entry;

typedef struct {
    u8 pad0[0x44];
    Entry entries[5];
} Cfg;

typedef struct {
    u8 score;
    u8 pad[4];
} Slot;

extern u16 D_800D0620;
extern u16 D_800D0622;
extern u16 D_800D0624;
extern u16 D_800D0626;
extern Group *D_800D0638;
extern Group *D_800D063C;
extern Group *D_800D0640;
extern Group *D_800D0644;
extern Cfg *gRecords;
extern Slot gDriverScores[];
s32 strCmp(const u8 *, const u8 *);

/* Adds 4 points to each active record's driver slot (slot 4 is the running total).
 * The driver slot is the first config name that matches the record's name, or slot 4 if none. */
#define TALLY_GROUP(n_recs, grp)                                               \
    g = grp;                                                                   \
    for (recIdx = 0; recIdx < n_recs; recIdx++) {                              \
        for (itemIdx = 0; itemIdx < g->count; itemIdx++) {                     \
            if (g->items[itemIdx].active == 1) {                               \
                for (slotIdx = 0; strCmp(gRecords->entries[slotIdx].name,      \
                                          g->items[itemIdx].name) != 0 && slotIdx < 4; \
                     slotIdx++) {                                              \
                }                                                              \
                gDriverScores[slotIdx].score += 4;                             \
                gDriverScores[4].score += 4;                                   \
            }                                                                  \
        }                                                                      \
    }

void tallyGroupPoints(void)
{
    u8 recIdx;
    u8 itemIdx;
    u8 slotIdx;
    Group *g;

    TALLY_GROUP(D_800D0620, D_800D0638);
    TALLY_GROUP(D_800D0622, D_800D063C);
    TALLY_GROUP(D_800D0624, D_800D0640);
    TALLY_GROUP(D_800D0626, D_800D0644);
}
