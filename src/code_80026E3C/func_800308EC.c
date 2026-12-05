#include "common.h"

/* Counts key hits in the two columns either side of the grid's centre column for each row pair.
 * Returns 1 when the lower side wins, 2 on a tie, 3 when the upper side wins, and 0 if neither side has two hits. */
s32 gridCenterColumnWinner(u8 *grid, s32 key) {
    s32 rowPairs; u32 rowLimit, key16, width, colEnd; u8 *gridCopy; u32 row; u8 hitsBelow, hitsAbove;
    u32 col, rowSpan, rowBase; u32 pad[2];
    u32 result;
    result = 0; hitsBelow = 0; hitsAbove = 0; row = 0;
    rowPairs = *(u16*)(grid + 0x88) - 1;
    if (rowPairs != 0) {
        width = *(u32*)(grid + 0x4C); key16 = key & 0xFFFF; rowLimit = rowPairs; colEnd = width + 2; rowBase = width;
        do {
            col = rowBase - 2; gridCopy = grid;
            if (col < colEnd) {
                do {
                    if (col < rowBase) {
                        if (((u16*)*(u8**)(grid + 0x70))[col + row * (*(u16*)(grid + 0x8A) - 1)] == key16) hitsBelow++;
                    }
                    else if (((u16*)*(u8**)(grid + 0x70))[col + row * (*(u16*)(grid + 0x8A) - 1)] == key16) {
                        do { hitsAbove++; } while (0);
                    }
                    rowSpan = *(u32*)(grid + 0x4C); rowBase = rowSpan; col++;
                } while (col < rowBase + 2);
            }
            row++; rowBase = width;
        } while (row < rowLimit);
    }
    if (hitsBelow >= 2 || hitsAbove >= 2) {
        result = 1;
        if (!(hitsAbove < hitsBelow)) { hitsBelow = (-(hitsBelow < hitsAbove) & 3) | 2; result = hitsBelow; }
    }
    return result;
}
