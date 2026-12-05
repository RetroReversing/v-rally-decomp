#include "common.h"

s32 str_icmp_gt(u8 *str, u8 *other);

/* One pass of a bubble sort over the name list. The count is at index 0x1F and
 * the names start at index 0x20. Walks back from the last name, swapping each
 * adjacent pair, and ends the pass at the first pair str_icmp_gt reports as greater. */
/* One bubble-sort pass over the name list (count at index 0x1F, names from 0x20). Walks back from the last name, swapping adjacent pairs, and stops at the first pair str_icmp_gt reports as out of order. */ /* One bubble-sort pass over the name list (count at index 0x1F, names from 0x20). Walks back from the last name, swapping adjacent pairs, and stops at the first pair str_icmp_gt reports as out of order. */ void sortNameListPass(AddrWord *nameList) {
    s32 idx;
    s32 stopPass;
    s32 tmpA;
    s32 tmpB;
    s32 hasPairs;

    idx = nameList[0x1F];
    stopPass = 0;
    hasPairs = (idx < 2) ^ 1;
    if (hasPairs) {
        do {
            if (str_icmp_gt((u8 *)nameList[idx + 0x20], (u8 *)nameList[idx + 0x1F]) != 0) {
                stopPass = 1;
            } else {
                tmpA = nameList[idx + 0x1F];
                tmpB = nameList[idx + 0x20];
                nameList[idx + 0x20] = tmpA;
                nameList[idx + 0x1F] = tmpB;
            }
            idx--;
        } while ((idx >= 2) & (stopPass == 0));
    }
}
