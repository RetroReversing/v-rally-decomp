#include "common.h"

extern void recordPutGlyphs(s32,s32,s32,s32);
extern u8 gGameState[];
extern u8 stream_state[];

/* Builds the six results rows from the row table at stream_state+28278. Each row's packed
 * 16-bit entry selects a name record. Rows 0-2 and 3-5 are written to two glyph blocks:
 * three letters (5 bits each, +'A') and a score taken from gGameState +27540 / +27544. */
void buildResultsRows(void) {
    s32 row; u32 rowSlot; u32 entry; u8 *nameRec; u8 *rowTable; s32 blockOff;
    rowTable=stream_state+28278; row=0; rowSlot=row&255;
    do {
        rowSlot=row&255;
        entry=*(u16 *)(rowTable+rowSlot*2+334);
        if(entry!=0xFFFF) {
            nameRec=stream_state+28198+(entry>>14)*14;
            if(rowSlot<3) {
                recordPutGlyphs(rowSlot,25,0,0); blockOff=rowSlot*16;
                stream_state[14312+blockOff]=((*(u16*)nameRec>>10)&31)+65;
                stream_state[14313+blockOff]=((*(u16*)nameRec>>5)&31)+65;
                stream_state[14314+blockOff]=(nameRec[1]&31)+65;
                {u8 flag=*(u8 *)(
#ifdef PORT
rowTable+rowSlot+331
#else
(s32)rowTable+rowSlot+331
#endif
); entry=entry&0x3fff; stream_state[14318+blockOff]=1;
                stream_state[14310+blockOff]=flag&15;}
                if(entry&1)entry=-entry;
                entry=*(s32 *)(gGameState+27540)-entry; *(s32 *)(stream_state+14306+blockOff)=entry;
                row++; goto tail;
            } else {
                recordPutGlyphs((row-3)&255,26,0,0); blockOff=(rowSlot-3)*16;
                stream_state[14376+blockOff]=((*(u16*)nameRec>>10)&31)+65;
                stream_state[14377+blockOff]=((*(u16*)nameRec>>5)&31)+65;
                stream_state[14378+blockOff]=(nameRec[1]&31)+65;
                {u8 flag=*(u8 *)(
#ifdef PORT
rowTable+rowSlot+328
#else
(s32)rowTable+rowSlot+328
#endif
); entry=entry&0x3fff; stream_state[14382+blockOff]=1;
                stream_state[14374+blockOff]=flag>>4;}
                if(entry&1)entry=-entry;
                entry=*(s32 *)(gGameState+27544)-entry; *(s32 *)(stream_state+14370+blockOff)=entry;
            }
        }
        row++; tail: ;
    } while((u32)(row&255)<6);
}
