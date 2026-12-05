#include "common.h"

typedef struct {u32 w[177];} Scene658;
extern u8 *gLeague,*gRecords,*gSelectState,*gSelectBuffer;
extern s32 *gStreamList; extern u8 D_800A1620[];extern Scene658 *gRoomTable[];extern s32 D_800AFA58,D_800D05D8;extern f64 D_800A56D8;
void loadStreamEntryTable(Scene658);void menu_draw_text_objs(Scene658,s32);void *selectGetEntry(u32);void selectSetupEntry(u8,u16);void select_arm_if_clear(void);
#ifdef PORT
void drawMenuItemBox(void *,s32);
#else
void drawMenuItemBox(s32,s32);
#endif
void drawBestTimesScreen(void);
void drawStreamItemBar(s32,s32,s16,s16,f32,f32,s32,s32);
#define H(p,o) (*(u16*)((u8*)(p)+(o)))
#define S(p,o) (*(s16*)((u8*)(p)+(o)))
#define P(p,o) (*(u8**)((u8*)(p)+(o)))

/* Per-frame update of the selected menu entry: resolves the entry's scene,
 * refreshes the scene's HUD icons, and draws them when the row is visible. */
void updateSelectedMenuEntry(void){
Scene658 scene;

f64 iconOffset;
s32 selected;
u8 iconIdx;
u8 *entry;
u8 *iconTypes;
#ifdef PORT
void *entryResult;
#else
s32 entryResult;
#endif
entry=P(gLeague,16)+S(gLeague,2)*20;
if(gSelectState[0x245]==0){
selected=entry[14]-entry[13];
H(gRecords,32)=selected;
gSelectState[0x23C]=D_800A1620[(u16)selected];
selectSetupEntry(entry[14],H(gRoomTable[gSelectState[0x23C]],20));
if(selected!=D_800AFA58){
if(*gStreamList)select_arm_if_clear();
if(gSelectState[0x2BE]==0){
loadStreamEntryTable(*gRoomTable[D_800A1620[H(gRecords,32)]]);
D_800AFA58=selected;
}
H(gRecords,34)=0;
}
#ifdef PORT
selectGetEntry(selected);
#else
(s32)selectGetEntry(selected);
#endif
scene=*gRoomTable[gSelectState[0x23C]];
}else{
#ifdef PORT
entryResult=selectGetEntry(H(gRecords,30)-1);
#else
entryResult=(s32)selectGetEntry(H(gRecords,30)-1);
#endif
scene=*gRoomTable[H(gRecords,30)];
drawMenuItemBox(entryResult,0);
}
menu_draw_text_objs(scene,0);
if(S(gLeague,2)==1)drawBestTimesScreen();
if(gSelectState[0x24D]==0 && gSelectState[0x2BE]==0){
iconIdx=0;
if(iconIdx<H(&scene,20)){
iconOffset=D_800A56D8;
iconTypes=(u8*)&scene+0x2BC;
do{
drawStreamItemBar(D_800D05D8,iconIdx,S(gSelectBuffer,0),(s16)(H(gSelectBuffer,2)+iconIdx*gSelectBuffer[8]),(f32)((f64)*(f32*)(gSelectBuffer+4)-iconOffset),*(f32*)(gSelectBuffer+4),iconTypes[iconIdx],255);
iconIdx++;
}while(iconIdx<H(&scene,20));
}
}
}
