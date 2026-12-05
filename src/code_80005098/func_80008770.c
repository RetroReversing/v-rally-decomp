#include "common.h"

typedef struct { s16 x,y,z,w; } __attribute__((packed, aligned(2))) Rect;

typedef struct { unsigned char pad[0x14]; void *p14; } DispCtx;
typedef struct { unsigned char pad0[4]; u16 type; u16 w; u16 h; unsigned char padc[6]; void *p10; void *p14; } Sprite;
typedef struct { u32 a,b; } Gfx;
extern u32 osVirtualToPhysical(void *);
extern Gfx *gsn_dp_load_texture_block(void *,u32,s32,u16,...);
extern Gfx *gfxLoadTextureTiles(void *,u32,s32,s32,...);
/* Appends the RDP commands that draw one sprite rectangle to the display list:
   a fixed header, then a texture-rect command for the sprite type (0x10, 0x100
   or 0xA0) that reads its image and palette from the sprite. Returns 0. */
s32 spriteAppendRectDl(DispCtx *dl, Sprite *sprite, s32 frame, void *rectSrc) {
 Rect rect; u32 physAddr; Gfx *texCmd; u32 p;
 rect=*(Rect*)rectSrc;
 { Gfx *d=dl->p14; dl->p14=d+1; d->a=0xD7000002; d->b=0x80008000; }
 { Gfx *d=dl->p14; dl->p14=d+1; d->a=0xE3001201; d->b=0x2000; }
 { Gfx *d=dl->p14; dl->p14=d+1; d->a=0xE3000C00; d->b=0x80000; }
 switch(sprite->type) { case 0x10:
  p=osVirtualToPhysical(*(void**)sprite->p14);
  texCmd=gsn_dp_load_texture_block(dl->p14,p,2,sprite->w,sprite->h,rect.x,rect.y,rect.z-1,rect.w-1,0,0,0,0,0,0,0);
  dl->p14=texCmd+1; texCmd->a=0xFD100000;
  #ifdef PORT
  p=osVirtualToPhysical((void *)(uintptr_t)(((u32*)sprite->p10)[frame&255])); texCmd->b=p;
#else
  p=osVirtualToPhysical(((u32*)sprite->p10)[frame&255]); texCmd->b=p;
#endif
  { Gfx *d=dl->p14; dl->p14=d+1;d->a=0xE8000000;d->b=0; }
  { Gfx *d=dl->p14;dl->p14=d+1;d->a=0xF5000100;d->b=0x7000000; }
  { Gfx *d=dl->p14;dl->p14=d+1;d->a=0xE6000000;d->b=0; }
  { Gfx *d=dl->p14;dl->p14=d+1;d->a=0xF0000000;d->b=0x703C000; }
  { Gfx *d=dl->p14;dl->p14=d+1;d->a=0xE7000000;d->b=0; break; }
 case 0x100:
  p=osVirtualToPhysical(*(void**)sprite->p14);
  texCmd=gfxLoadTextureTiles(dl->p14,p,2,1,sprite->w,sprite->h,rect.x,rect.y,rect.z-1,rect.w-1,0,0,0,0,0,0,0);
  dl->p14=texCmd+1;texCmd->a=0xFD100000;
  #ifdef PORT
  p=osVirtualToPhysical((void *)(uintptr_t)(((u32*)sprite->p10)[frame&255])); texCmd->b=p;
#else
  p=osVirtualToPhysical(((u32*)sprite->p10)[frame&255]);texCmd->b=p;
#endif
  { Gfx *d=dl->p14;dl->p14=d+1;d->a=0xE8000000;d->b=0; }
  { Gfx *d=dl->p14;dl->p14=d+1;d->a=0xF5000100;d->b=0x7000000; }
  { Gfx *d=dl->p14;dl->p14=d+1;d->a=0xE6000000;d->b=0; }
  { Gfx *d=dl->p14;dl->p14=d+1;d->a=0xF0000000;d->b=0x73FC000; }
  { Gfx *d=dl->p14;dl->p14=d+1;d->a=0xE7000000;d->b=0; break; }
 case 0xA0: {
 Gfx *tileCmd;
  p=osVirtualToPhysical(*(void**)sprite->p14);
  tileCmd=gfxLoadTextureTiles(dl->p14,p,0,3,sprite->w,sprite->h,rect.x,rect.y,rect.z-1,rect.w-1,0,0,0,0,0,0,0);
  dl->p14=tileCmd+1;tileCmd->a=0xE3001001;tileCmd->b=0; break;
 }
 }
 return 0;
}
