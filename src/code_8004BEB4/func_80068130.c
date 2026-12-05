#include "common.h"

typedef struct Obj Obj;

struct Obj { void *next;
 u8 pad0[0xB];
 u8 f;
 u8 g;
 u8 h;
 u8 pad12[8];
 u8 enabled;
 };

struct Item { u8 pad[14];
 u8 value;
 u8 tail[5];
 };

typedef struct { u8 pad0[2];
 s16 count;
 u8 pad4[0xC];
 struct Item *items;
 } Manager;

typedef struct { u8 pad0[0x228];
 u8 cur;
 u8 prev;
 u8 pad22A[0x1B];
 u8 flag;
 } State;

extern Manager *gLeague;
 extern u8 *gRecords;
 extern State *gSelectState;

void selectAddLine(s32,s32,s32,s32);void *selectGetEntry(u32);void *textObjGet(u32);
 void recordSetByte9(Manager *,s32,s32);

/* Sets up the league result menu from the four record slots in gRecords. Slots whose
   byte at +0x44 (stride 0x28) is 0x5B or more count as qualified. Sets up the menu
   for the qualified or unqualified case, updates the saved cursor in gSelectState, and
   returns the chosen menu value (12 or 13). */
s32 setupLeagueResultMenu(void) {
 s8 qualifiedCount=0, firstOpen=-1, slotIdx=0;
 union { s32 ret;
 Obj *obj;
 } result;
 Obj *menuItem;
 u8 *recBase=gRecords+0x44;

 do { if (recBase[(s8)slotIdx*0x28]>=0x5b) qualifiedCount++;
 else if(firstOpen<0) firstOpen=slotIdx;
 slotIdx++;
 } while(slotIdx<4);

 result.obj=selectGetEntry(1);

 if(!qualifiedCount){recordSetByte9(gLeague,13,0);
result.obj->f=0x50;
result.obj->g=0x50;
result.obj->h=0x50;
 gLeague->items[gLeague->count].value=12;
 menuItem=textObjGet(7);
menuItem->enabled=1;
menuItem=menuItem->next;
result.ret=12;
menuItem->enabled=1;
}
 else {menuItem=textObjGet(7);
menuItem->enabled=0;
menuItem=menuItem->next;
menuItem->enabled=0;
recordSetByte9(gLeague,13,1);
result.obj->f=0xc8;
result.obj->g=0xc8;
result.obj->h=0xc8;
recordSetByte9(gLeague,12,1);
if(qualifiedCount==4){recordSetByte9(gLeague,12,0);
result.obj=selectGetEntry(0);
result.obj->f=0x50;
result.obj->g=0x50;
result.obj->h=0x50;
result.ret=13;
 gLeague->items[gLeague->count].value=13;
}else {result.ret=12;
 gLeague->items[gLeague->count].value=12;
}
}
 if(!gSelectState->flag){selectAddLine(15,16,2,5);
gSelectState->flag=1;
 }
 slotIdx=gSelectState->cur;
if((u8)slotIdx<4&&recBase[(s8)slotIdx*0x28]<0x5b)gSelectState->prev=slotIdx;
else {gSelectState->cur=firstOpen;
gSelectState->prev=firstOpen;
};
return result.ret;

}
