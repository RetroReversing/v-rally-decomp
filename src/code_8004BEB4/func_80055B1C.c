#include "common.h"

typedef struct {s32 a,b,c,d;} W55;
typedef struct {s32 a,b,c,d;} __attribute__((packed)) P55;
typedef struct {u8 *data;u16 count;} SrcBlock;
extern u8 gOrderState[],textNameFeux[],textNameStop[];
s32 strCmp(void *,void *);

/* Copies rows of 16 bytes from a source block into the output, 34 bytes of output per
 * row, and writes an all-0xFF pattern into the row when its record name is FEUX or STOP.
 * Advances the output pointer past each row. */
void hudCopyRecordRows(u8 **outPtr,SrcBlock *block){
u8 *name;u8 *srcCur;u8 *srcBase,*dstCur,*rowEnd;u16 *idxPtr;u16 rowCount;s32 rowNum;s32 pad[2];
rowCount=block->count;srcBase=block->data;rowNum=0;
if(rowCount){u8 blankByte=255;idxPtr=(u16 *)(srcBase+32);do {
dstCur=*outPtr;
srcCur=srcBase;
#ifdef PORT
if(((uintptr_t)srcBase|(uintptr_t)dstCur)&3){
#else
if(((u32)srcBase|(u32)dstCur)&3){
#endif
rowEnd=(u8 *)idxPtr;do{*(P55 *)dstCur=*(P55 *)srcCur;srcCur+=16;dstCur+=16;}while(srcCur!=rowEnd);}
else {rowEnd=(u8 *)idxPtr;do{*(W55 *)dstCur=*(W55 *)srcCur;srcCur+=16;dstCur+=16;}while(srcCur!=rowEnd);}
{ s32 head=*(s16 *)srcCur; *(s16 *)dstCur=head; }
(*outPtr)[3]=10;
name=*(u8 **)(gOrderState+0x237c)+*idxPtr*20;
if(strCmp(name,textNameFeux)==0 || strCmp(name,textNameStop)==0){
(*outPtr)[0]=blankByte;(*outPtr)[1]=blankByte;(*outPtr)[2]=blankByte;
(*outPtr)[4]=blankByte;(*outPtr)[5]=blankByte;(*outPtr)[6]=blankByte;(*outPtr)[7]=blankByte;
(*outPtr)[8]=blankByte;(*outPtr)[9]=blankByte;(*outPtr)[10]=blankByte;(*outPtr)[11]=blankByte;
(*outPtr)[12]=blankByte;(*outPtr)[13]=blankByte;(*outPtr)[14]=blankByte;(*outPtr)[15]=blankByte;}
idxPtr+=17;rowNum++;*outPtr+=34;srcBase+=34;
}while(rowNum<rowCount);}}
