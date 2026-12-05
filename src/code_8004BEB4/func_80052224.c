#include "common.h"

extern char *gTextLines;
extern char gTagRou[];
int strncmp(char *a, char *b, int c);
void order_table_swap(int a, int b);

/* Walks count 20-byte records and moves each one whose first 3 bytes match
 * gTagRou to the front of the order table, keeping the matches in order. */
/* Walks recCount 20-byte text records and moves each one whose first 3 bytes match gTagRou ("ROU") to the front of the order table, keeping matches in order. */ void orderRouTextLinesFirst(int recCount) {
    char pad[8];
    int matchCount = 0;
    int idx = 0;
    int recOff;

    if (recCount > 0) {
        recOff = 0;
        do {
            if (strncmp(gTextLines + recOff, gTagRou, 3) == 0) {
                int matchSlot = matchCount & 0xFFFF;
                matchCount++;
                order_table_swap(idx & 0xFFFF, matchSlot);
            }
            idx++;
            recOff += 0x14;
        } while (idx < recCount);
    }
}
