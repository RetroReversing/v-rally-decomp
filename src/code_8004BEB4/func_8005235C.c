#include "common.h"

extern char *gTextLines;
extern char D_800A5020[];
int strncmp(char *a, char *b, int c);
void order_table_swap(int a, int b);

/* Walks the first `count` 20-byte records of the table at gTextLines. Each record whose 4-byte
 * name at +2 matches D_800A5020 is reported to order_table_swap with its index and its running
 * match number. */
/* Walks the first count 20-byte records of the text table; each record whose tag at +2 is "RTE_" is reported to order_table_swap with its index and running match number. */ void textTableReportRteEntries(int count) {
    char pad[8];
    int matchCount = 0;
    int index = 0;
    int byteOffset;

    if (count > 0) {
        byteOffset = 0;
        do {
            if (strncmp(gTextLines + byteOffset + 2, D_800A5020, 4) == 0) {
                int matchIndex = matchCount & 0xFFFF;
                matchCount++;
                order_table_swap(index & 0xFFFF, matchIndex);
            }
            index++;
            byteOffset += 0x14;
        } while (index < count);
    }
}
