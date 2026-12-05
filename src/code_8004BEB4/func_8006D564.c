#include "common.h"

typedef struct Item {
    s32 w[4];
} Item;
typedef struct Group {
    Item item[4];
} Group;
typedef struct Record {
    s32 w[5];
    u16 count;
    u8 pad16[0x2C - 0x16];
    Group groups[10];
    u8 pad2AC[0x18];
} Record;
typedef struct Slot {
    u8 pad00[0x28];
} Slot;
typedef struct Game {
    u8 pad00[0x1E];
    u16 mode;
    u16 sel;
    u16 sub;
    u8 pad24[0x44 - 0x24];
    Slot slots[4];
} Game;
extern Game *gRecords;
extern Record *gRoomTable[5];
extern Group gSplitTimes[12];
extern Group gBestTimeRecords[4];
extern Item D_800C3A50[];
extern s8 gSavePending;
extern u8 gTimesIniName[];
extern s32 record_item_match_clear(void *, s32);
extern void rebuildSplitTimes(void *);
extern long build_glyph_lookup(void);
extern void pack_tile_rows(void);
extern void store_split_deltas(void);
extern void update_split_deltas(void);
extern void buildRaceRankKeys(void);
extern void UpdateChannelDeltas(void);
extern void glyph_record_reset(u8);
extern void unpackRecord(u8);
extern void recordGlyphPack(u8);
extern s32 saveRaceToPak(void);
extern s32 text_load_and_parse(u8 *, u8 *);
extern void buildRecordTable(void);
extern void clearRaceData(void);
extern void hiscore_update_season_standings(void);

#define GROUP(p, j) ((Group *)((u8 *)(p) + ((j) * 0x40 + 0x2C)))

/* Clears the given slot's entries from every record group and split table, then rebuilds the split times and saves the race record to the pak. */ /* Clears the given slot's entries from every record group and split table, then rebuilds the split times and saves the race record to the pak. */ void records_apply_slot(s32 slot)
{
    Record *r;
    Group *g;
    u8 i;
    u8 j;
    u8 *p;
    u8 item_i;
    u8 mode;
    u8 sel;
    u8 sub;

    mode = gRecords->mode;
    sel = gRecords->sel;
    sub = gRecords->sub;
    for (i = 0; i < 8; i++) {
        r = &gRoomTable[0][i];
        for (j = 0; j < r->count; j++) {
            item_i = 0;
            g = GROUP(r, j);
            for (; item_i < 3; item_i++) {
                record_item_match_clear(&g->item[item_i], (u8)slot);
            }
            gRecords->mode = 0;
            gRecords->sel = i;
            gRecords->sub = j;
            build_glyph_lookup();
        }
    }
    for (j = 0; j < 4; j++) {
        r = gRoomTable[1];
        item_i = 0;
        p = (u8 *)GROUP(r, j);
        for (; item_i < 3; item_i++) {
            record_item_match_clear(&((Group *)p)->item[item_i], (u8)slot);
        }
        gRecords->mode = 1;
        gRecords->sel = 0;
        gRecords->sub = j;
        pack_tile_rows();
    }
    for (j = 0; j < 5; j++) {
        r = gRoomTable[2];
        item_i = 0;
        p = (u8 *)GROUP(r, j);
        for (; item_i < 3; item_i++) {
            record_item_match_clear(&((Group *)p)->item[item_i], (u8)slot);
        }
        gRecords->mode = 2;
        gRecords->sel = 0;
        gRecords->sub = j;
        pack_tile_rows();
    }
    for (j = 0; j < 6; j++) {
        p = (u8 *)gRoomTable[3];
        item_i = 0;
        p = (u8 *)GROUP(p, j);
        for (; item_i < 3; item_i++) {
            record_item_match_clear(&((Group *)p)->item[item_i], (u8)slot);
        }
        gRecords->mode = 3;
        gRecords->sel = 0;
        gRecords->sub = j;
        pack_tile_rows();
    }
    for (j = 0; j < 3; j++) {
        p = (u8 *)gRoomTable[4];
        item_i = 0;
        p = (u8 *)GROUP(p, j);
        for (; item_i < 3; item_i++) {
            record_item_match_clear(&((Group *)p)->item[item_i], (u8)slot);
        }
        gRecords->mode = 4;
        gRecords->sel = 0;
        gRecords->sub = j;
        pack_tile_rows();
    }
    for (i = 0; i < 12; i++) {
        for (item_i = 0; item_i < 3; item_i++) {
            record_item_match_clear(&gSplitTimes[i].item[item_i], (u8)slot);
        }
        gRecords->sel = i;
        store_split_deltas();
    }
    for (i = 0; i < 4; i++) {
        for (item_i = 0; item_i < 3; item_i++) {
            record_item_match_clear(&gBestTimeRecords[i].item[item_i], (u8)slot);
        }
        update_split_deltas();
    }
    for (item_i = 0; item_i < 3; item_i++) {
        record_item_match_clear(&D_800C3A50[item_i], (u8)slot);
        buildRaceRankKeys();
        record_item_match_clear(&D_800C3A50[item_i + 12], (u8)slot);
        UpdateChannelDeltas();
    }
    gRecords->mode = mode;
    gRecords->sel = sel;
    gRecords->sub = sub;
    glyph_record_reset(slot);
    unpackRecord(slot);
    gRecords->slots[(u8)slot].pad00[0] = 0x5B;
    recordGlyphPack(slot);
    saveRaceToPak();
    gSavePending = j = 0;
    text_load_and_parse(gTimesIniName, 0);
    buildRecordTable();

    mode = gRecords->mode;
    sel = gRecords->sel;
    sub = gRecords->sub;
    for (i = 0; i < 8; i++) {
        p = (u8 *)&gRoomTable[0][i];
        for (j = 0; j < ((Record *)p)->count; j++) {
            gRecords->mode = 0;
            gRecords->sel = i;
            gRecords->sub = j;
            rebuildSplitTimes(GROUP(p, j));
            build_glyph_lookup();
        }
    }
    for (j = 0; j < 4; j++) {
        gRecords->mode = 1;
        gRecords->sel = 0;
        gRecords->sub = j;
        p = (u8 *)gRoomTable[1];
        rebuildSplitTimes(GROUP(p, j));
        pack_tile_rows();
    }
    for (j = 0; j < 5; j++) {
        gRecords->mode = 2;
        gRecords->sel = 0;
        gRecords->sub = j;
        p = (u8 *)gRoomTable[2];
        rebuildSplitTimes(GROUP(p, j));
        pack_tile_rows();
    }
    for (j = 0; j < 6; j++) {
        gRecords->mode = 3;
        gRecords->sel = 0;
        gRecords->sub = j;
        p = (u8 *)gRoomTable[3];
        rebuildSplitTimes(GROUP(p, j));
        pack_tile_rows();
    }
    for (j = 0; j < 3; j++) {
        gRecords->mode = 4;
        gRecords->sel = 0;
        gRecords->sub = j;
        p = (u8 *)gRoomTable[4];
        rebuildSplitTimes(GROUP(p, j));
        pack_tile_rows();
    }
    for (i = 0; i < 12; i++) {
        gRecords->sel = i;
        rebuildSplitTimes(&gSplitTimes[i]);
        store_split_deltas();
    }
    for (i = 0; i < 4; i++) {
        rebuildSplitTimes(&gBestTimeRecords[i]);
        update_split_deltas();
    }
    rebuildSplitTimes((Group *)D_800C3A50);
    buildRaceRankKeys();
    rebuildSplitTimes((Group *)&D_800C3A50[12]);
    UpdateChannelDeltas();
    gRecords->mode = mode;
    gRecords->sel = sel;
    gRecords->sub = sub;
    clearRaceData();
    hiscore_update_season_standings();
}
