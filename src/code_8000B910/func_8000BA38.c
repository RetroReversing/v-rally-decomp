#include "common.h"

extern s32 view_get_ctx_id(s32);
extern u8 *gfx_get_dl(s32);
extern void gfx_set_dl(s32, u8 *);
extern u8 *allocOrderRecordOffset(void);
/* Copies a 96-byte object record (24 words), handling overlap by copying backwards. */
static __inline__ void copyObj(u8*d,u8*s){u32 *a,*b;int n;if(d<s+96&&s<d){a=(u32*)(s+96);b=(u32*)(d+96);n=24;do{--a;--b;--n;*b=*a;}while(n);}else{a=(u32*)s;b=(u32*)d;n=24;do{u32 v=*a++;--n;*b++=v;}while(n);}}
extern u32 D_8009B5D0;

/* One display-list command: two words written at p, which advances past it. On the PC a
 * command is two pointer-sized words, so the second word can hold an address. */
#ifdef PORT
#define GCMD(p, a, b) { uintptr_t *g = (uintptr_t *)(p); p += 16; g[0] = (a); g[1] = (uintptr_t)(b); }
#else
#define GCMD(p, a, b) { u32 *g = (u32 *)(p); p += 8; g[0] = (a); g[1] = (u32)(b); }
#endif

/* Draws one sprite object: sets its scale from scale_key, places it at
 * (x_pos, y_pos), and writes its display list (tint colour tint_r/g/b/a) into the
 * buffer from gfx_get_dl. For mode 8 it also emits two offset copies of the
 * object, positioned from its size table. */
void draw_sprite_obj(s32 ctx_id,s32 x_pos,s32 y_pos,u8 *obj,s32 mode,u8 scale_key,u8 tint_r,u8 tint_g,u8 tint_b,u8 tint_a){
 u8 *o=obj; s32 x=x_pos,y=y_pos;
 s32 q=view_get_ctx_id(ctx_id);u8 *dup,*p=gfx_get_dl(q);u16 v;
 GCMD(p, 0xDE000000, &D_8009B5D0);
 switch(scale_key){case 0xc8:v=0x200;goto scale;case 0x96:v=0x300;goto scale;case 0x4b:v=0x600;goto scale;case 0x19:v=0x1000;goto scale;case 0x32:v=0x800;goto scale;case 0x64:v=0x400;scale:*(u16*)(o+0x42)=v;*(u16*)(o+0x4a)=v;break;}
 *(u16*)(o+0x40)=x*4;*(u16*)(o+0x48)=y*4;
 GCMD(p, 0xE200001C, 0x5041C8);
 GCMD(p, 0xFCFFFE61, 0xFF64F3FF);
 GCMD(p, 0xFA000000, ((u32)tint_r<<24)|((u32)tint_g<<16)|((u32)tint_b<<8)|tint_a);
 GCMD(p, 0xFB000000, 0);
 GCMD(p, 0xE3000A01, 0);
 GCMD(p, 0xE3001001, 0);
 GCMD(p, 0xE7000000, 0);
 GCMD(p, 0x05000017, o+0x28);
 if(mode==0){GCMD(p, 0x0800002F, o+0x28);}
 else if(mode==8){
o[0x57]=0x10;GCMD(p, 0x0800002f, o+0x28);GCMD(p, 0xe7000000, 0);
dup=allocOrderRecordOffset();copyObj(dup,o);dup[0x57]=0x11;
{s32 h=y*4; s32 w=(x+*(u16*)(*(u8**)(o+12)+6))*4; *(u16*)(dup+0x48)=h;*(u16*)(dup+0x40)=w;}
GCMD(p, 0x0800002f, dup+0x28);GCMD(p, 0xe7000000, 0);
dup=allocOrderRecordOffset();copyObj(dup,o);dup[0x57]=0;*(u16*)(dup+0x40)=x*4;*(u16*)(dup+0x48)=(y+*(u16*)(*(u8**)(o+12)+8))*4;
GCMD(p, 0x0800002f, dup+0x28);GCMD(p, 0xe7000000, 0);
dup=allocOrderRecordOffset();copyObj(dup,o);dup[0x57]=1;*(u16*)(dup+0x40)=(x+*(u16*)(*(u8**)(o+12)+6))*4;*(u16*)(dup+0x48)=(y+*(u16*)(*(u8**)(o+12)+8))*4;
GCMD(p, 0x0800002f, dup+0x28);GCMD(p, 0xe7000000, 0);}
 gfx_set_dl(q,p);
}
