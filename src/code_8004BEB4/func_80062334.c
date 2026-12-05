#include "common.h"

extern u16 gRecordFieldA;
extern u16 gRecordFieldB;
extern u16 gNumberBuf;
extern void *gSlotState;

/* Copies slot config halfwords (time/position/record values) from globals into the current slot record. */
/* Writes the three 16-bit config globals into the current slot record at +0x1E, +0x20 and +0x22. */ /* Writes the three 16-bit globals gRecordFieldA, gRecordFieldB and gNumberBuf into the current slot record at +0x1E, +0x20 and +0x22 (the inverse of copyCurrentRecordFields). */ void slotRecordWriteConfig(void) {
    u16 timeValue;
    u16 posValue;
    u16 recordValue;
    char *slotRec;

    slotRec = (char *)gSlotState;
    timeValue = gRecordFieldA;
    posValue = gRecordFieldB;
    recordValue = gNumberBuf;
    *(s16 *)(slotRec + 0x1E) = timeValue;
    *(s16 *)(slotRec + 0x20) = posValue;
    *(s16 *)(slotRec + 0x22) = recordValue;
}
