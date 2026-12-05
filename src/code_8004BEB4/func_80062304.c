#include "common.h"

extern unsigned short gRecordFieldA;
extern unsigned short gRecordFieldB;
extern short gNumberBuf;

extern char stream_state[];

/* Copies three 16-bit fields of the current stream record (the pointer at stream_state + 0x32F2) into gRecordFieldA, gRecordFieldB and gNumberBuf. */
/* Copies three 16-bit fields (+0x1E, +0x20, +0x22) of the current stream record into gRecordFieldA, gRecordFieldB and gNumberBuf. */ void copyCurrentRecordFields(void)
{
    u16 fieldA;
    u16 fieldB;
    char *rec;

    rec = *(char **)(stream_state + 0x32F2);
    fieldA = *(u16 *)(rec + 0x1E);
    fieldB = *(u16 *)(rec + 0x20);
    rec = (char *)*(u16 *)(rec + 0x22);
    gRecordFieldA = fieldA;
    gRecordFieldB = fieldB;
    gNumberBuf = (s16)rec;
}
