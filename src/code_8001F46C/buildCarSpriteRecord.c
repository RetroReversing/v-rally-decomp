#include "common.h"

extern u8 stream_state[];
extern u8 gOrderState[];
extern u16 g_obj_state_copy;

s32 list_nth_node(s32,s32);
void *poolAlloc(s32,s32);
void *memset(void *,s32,s32);

/* Builds the per-object sprite record for obj from the car state in car:
 * a fixed record for mode 1, otherwise positions taken from the car's fields.
 * Copies the sprite's header words into obj's output block and stores the record. */
void buildCarSpriteRecord(s32 *car, s32 *obj) {
 u8 *sprite;
 u8 *out;
 u8 *rec;
 s32 halfOffset, offset, posX, spriteW;
 s32 w_size, h_size;

 sprite = *(u8 **)(stream_state+0x5dce);

 *(u16*)(sprite+0x24)+=0x46;
 *(u16*)(sprite+0x26)+=0x46;
 *(u16*)(sprite+0x2a)+=0x46;

 *(u16*)(sprite+0x24)+=0x46;
 *(u16*)(sprite+0x26)+=0x46;
 *(u16*)(sprite+0x2a)+=0x46;

 out=*(u8 **)(obj+0x22);
 *(u8 **)out=sprite;

 *(s32*)(*(u8 **)(obj+0x22)+4)=*(s32*)(*(u8 **)(sprite+0x10));

 *(s32*)(*(u8 **)(obj+0x22)+8)=*(s32*)(*(u8 **)(sprite+0x10)+4);

 *(s32*)(*(u8 **)(obj+0x22)+0xc)=*(s32*)(*(u8 **)(sprite+0x10)+8);

 *(s32*)(*(u8 **)(obj+0x22)+0x10)=*(s32*)(*(u8 **)(sprite+0x10)+0xc);

 *(s32*)(*(u8 **)(obj+0x22)+0x14)=*(s32*)(*(u8 **)(sprite+0x10)+0x10);

 *(s32*)(*(u8 **)(obj+0x22)+0x68)=list_nth_node(*(s32*)((u8 *)gOrderState+0x87f4),0);

 rec=poolAlloc(1,0x20);
 memset(rec,0,0x20);

 if(*(s32*)((u8*)car+0x44)==1){
  w_size=0x4b;
  h_size=10;

  *(s16*)rec=w_size;
  *(s16*)(rec+2)=h_size;
  *(s16*)(rec+4)=0xfa;
  *(s16*)(rec+0xc)=-0xfa;

  *(s16*)(rec+0x10)=0x50;
  *(s16*)(rec+0x16)=0x50;
  *(s16*)(rec+0x12)=0x50;
  *(s16*)(rec+0x18)=0x50;

  *(s16*)(rec+8)=w_size;
  *(s16*)(rec+0xa)=h_size;

  *(s16*)(rec+0x14)=0x28;
  *(s16*)(rec+0x1a)=0x28;

 }else{
  spriteW=*(s32*)((u8*)car+0x90);
  halfOffset=*(s32*)((u8 *)gOrderState+0x82ac);
  *(s16*)rec=spriteW;
  posX=*(s32*)((u8*)car+0xdc);
  halfOffset=halfOffset/2;
  offset=g_obj_state_copy-10;

  posX+=halfOffset;
  posX+=offset;
  *(s16*)(rec+2)=posX;
  *(s16*)(rec+4)=*(s32*)((u8*)car+0x128);
  *(s16*)(rec+8)=*(s32*)((u8*)car+0x174);

  *(s16*)(rec+0xa)=*(s32*)((u8*)car+0x1c0)+halfOffset+offset;
  *(s16*)(rec+0xc)=*(s32*)((u8*)car+0x20c);

  *(s16*)(rec+0x10)=*(s32*)((u8*)car+0x258);
  *(s16*)(rec+0x16)=*(s32*)((u8*)car+0x258);

  *(s16*)(rec+0x12)=*(s32*)((u8*)car+0x2a4);
  *(s16*)(rec+0x18)=*(s32*)((u8*)car+0x2a4);

  *(s16*)(rec+0x14)=*(s32*)((u8*)car+0x2f0);
  *(s16*)(rec+0x1a)=*(s32*)((u8*)car+0x2f0);

  if(*(s32*)((u8*)car+0x44)==11){*(s16*)(rec+0x1c)=*(s32*)((u8*)car+0x33c);
  *(s16*)(rec+0x1e)=*(s32*)((u8*)car+0x388)+halfOffset+offset;
 }
  else{*(s16*)(rec+0x1c)=*(u16*)(rec+8)-10;
  *(s16*)(rec+0x1e)=*(u16*)(rec+0xa);
 }
 }
 *(u8 **)(*(u8 **)(obj+0x22)+0x7c)=rec;

}
