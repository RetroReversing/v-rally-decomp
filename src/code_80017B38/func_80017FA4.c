#include "common.h"

extern u8 stream_state[];

/* Clears per-cell bits for one map/grid object: a cell is zeroed when its bit is set in
   the cell array (0x70) and the matching flags are not masked out. Cells with the
   tile kind 8 are set to 2. Then the low nibble of each cell is kept. */
void trackClearCellBits(u8 *obj)
{
#ifdef PORT
    u16 *skipMask;
    s32 cellCount;
    s32 cellOff;
    u8 *tileInfo;
    s32 endOff;
    u16 cellVal;
    s32 kindMatch;
    s32 kindFix;
    s32 wMinus1;
    s32 hMinus1;
    u8 *cell;
    u16 *cellPtr;

    wMinus1 = *(u16 *)(obj + 0x8A);
    wMinus1 -= 1;
    hMinus1 = *(u16 *)(obj + 0x88);
    hMinus1 -= 1;
    cellCount = wMinus1 * hMinus1;

    if (cellCount > 0) {
        skipMask = (u16 *)(stream_state + 0x767E);
        tileInfo = *(u8 **)(stream_state + 0x32F2);
        kindMatch = 8;
        kindFix = 2;
        cellOff = 0;
        endOff = cellCount * 2;
        do {
            if (!(*skipMask & 0x8000)) {
                cell = *(u8 **)(obj + 0x70) + cellOff;
                if (*(u16*)cell & 0x8000) {
                    *(u16*)cell = 0;
                }
            }
            if (!(*skipMask & 0x4000)) {
                cell = *(u8 **)(obj + 0x70) + cellOff;
                if (*(u16*)cell & 0x4000) {
                    *(u16*)cell = 0;
                }
            }
            if (!(*skipMask & 0x2000)) {
                cell = *(u8 **)(obj + 0x70) + cellOff;
                if ((*(u16*)cell & 0x2000) && (*(u32 *)(obj + 0x60) & 0x13)) {
                    *(u16*)cell = 0;
                }
            }
            if (!(*skipMask & 0x1000)) {
                cell = *(u8 **)(obj + 0x70) + cellOff;
                if ((*(u16*)cell & 0x1000) && (*(u32 *)(obj + 0x60) & 4)) {
                    *(u16*)cell = 0;
                }
            }
            if (*(u16 *)(tileInfo + 0x1E) == kindMatch) {
                cell = *(u8 **)(obj + 0x70) + cellOff;
                if (*(u16*)cell == 0) {
                    *(u16*)cell = kindFix;
                }
            }
            cellPtr = (u16*)(*(u8 **)(obj + 0x70) + cellOff);
            cellVal = *cellPtr;
            cellOff += 2;
            *cellPtr = cellVal & 0xF;
        } while (cellOff < endOff);
    }
#else
    u16 *skipMask;
    s32 cellAddr;
    s32 cellOff;
    u8 *tileInfo;
    s32 endOff;
    u16 cellVal;
    s32 kindMatch;
    s32 kindFix;
    s32 wMinus1;
    s32 hMinus1;
    u16 *cellPtr;

    wMinus1 = *(u16 *)(obj + 0x8A);
    wMinus1 -= 1;
    hMinus1 = *(u16 *)(obj + 0x88);
    hMinus1 -= 1;
    cellAddr = wMinus1 * hMinus1;

    if (cellAddr > 0) {
        skipMask = (u16 *)(stream_state + 0x767E);
        tileInfo = *(u8 **)(stream_state + 0x32F2);
        kindMatch = 8;
        kindFix = 2;
        cellOff = 0;
        endOff = cellAddr * 2;
        do {
            if (!(*skipMask & 0x8000)) {
                cellAddr = cellOff + *(u32 *)(obj + 0x70);
                if (*(u16*)cellAddr & 0x8000) {
                    *(u16*)cellAddr = 0;
                }
            }
            if (!(*skipMask & 0x4000)) {
                cellAddr = cellOff + *(u32 *)(obj + 0x70);
                if (*(u16*)cellAddr & 0x4000) {
                    *(u16*)cellAddr = 0;
                }
            }
            if (!(*skipMask & 0x2000)) {
                cellAddr = cellOff + *(u32 *)(obj + 0x70);
                if ((*(u16*)cellAddr & 0x2000) && (*(u32 *)(obj + 0x60) & 0x13)) {
                    *(u16*)cellAddr = 0;
                }
            }
            if (!(*skipMask & 0x1000)) {
                cellAddr = cellOff + *(u32 *)(obj + 0x70);
                if ((*(u16*)cellAddr & 0x1000) && (*(u32 *)(obj + 0x60) & 4)) {
                    *(u16*)cellAddr = 0;
                }
            }
            if (*(u16 *)(tileInfo + 0x1E) == kindMatch) {
                cellAddr = cellOff + *(u32 *)(obj + 0x70);
                if (*(u16*)cellAddr == 0) {
                    *(u16*)cellAddr = kindFix;
                }
            }
            cellPtr = (u16*)(cellOff + *(u32*)(obj + 0x70));
            cellVal = *cellPtr;
            cellOff += 2;
            *cellPtr = cellVal & 0xF;
        } while (cellOff < endOff);
    }
#endif
}
