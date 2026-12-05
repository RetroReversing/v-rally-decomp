#include "common.h"

typedef struct 
{
  u8 pad[0xA];
} Data10;
typedef struct 
{
  u8 pad[0x20];
  s32 state;
} State4;
typedef struct 
{
  u8 pad[0x4];
  State4 *p4;
} Obj10;
typedef struct 
{
  u8 pad[0x10];
  Obj10 *p10;
} Root;
typedef struct 
{
  u8 pad[0x288];
  void (*f288)(void);
  void (*f28c)(void);
} Config;
typedef struct 
{
  s32 a;
  s32 b;
  s16 c;
  s8 d;
} Params;
extern s32 gRaceFlags;
extern Config *gSelectState;
extern Params sLeagueParamsController;
extern Params sLeagueParamsSramError;
extern Params sLeagueParamsLangChoice;
extern Params sLeagueParamsLogoEden;
extern u8 gOrderState[];
extern Root *gLeague;
extern s32 gSelectStepMode;
void stub_noop_80084AF4(void);
void padInitRumblePak4(void);
s32 pad_port_disconnected(s32);
void select_reset_text_default(s32, s32);
void resetOrderSlots(void);
void select_begin_reset(void);
s32 cont_port_is_connected(s32, s32);
void order_set_timeout(void);
void drawCountdownTimer(void);
void select_touch_first_entry(void);

/* Picks the attract/league state for the menu: sets the league state code, copies the
 * matching parameter block into the config and installs the menu callbacks. The
 * state depends on the save-slot checks: state 1 when no slot is valid, 2 when the
 * flag bit is set, 3 when the count is zero, otherwise a slot scan decides between
 * the normal state (5) and the plain callback. */
/* Picks the league/menu state from the save-slot checks: sets the league state code, copies the matching parameter block into the select state and installs the menu callbacks. */ s32 selectChooseLeagueState(s32 setupA, s32 setupB)
{
  s32 port;
  s32 i;
  u32 flagBits;
  s32 allPortsOk;
  u32 portCount;
  void (*fn)(void);
  u8 slotCount;
  Root *root;
  stub_noop_80084AF4();
  padInitRumblePak4();
  if ((pad_port_disconnected(0) == 0) || ((slotCount = gOrderState[0x7D50]) == 0))
  {
    ;
    gLeague->p10->p4->state = 1;
    ;
    __builtin_memcpy(((u8 *) gSelectState) + 0x1f8, &sLeagueParamsController, 11);
    select_reset_text_default(setupA, setupB);
    fn = order_set_timeout;
    gSelectState->f288 = fn;
    gSelectState->f28c = drawCountdownTimer;
    goto done;
  }
  if ((short) (flagBits = gRaceFlags & 0x8000))
  {
    ;
    gLeague->p10->p4->state = 2;
    ;
    __builtin_memcpy(((u8 *) gSelectState) + 0x1f8, &sLeagueParamsSramError, 10);
    select_reset_text_default(setupA, setupB);
    return 0;
  }
  allPortsOk = 1;
  if (gSelectStepMode == 0)
  {
    gLeague->p10->p4->state = 3;
    ;
    __builtin_memcpy(((u8 *) gSelectState) + 0x1f8, &sLeagueParamsLangChoice, 11);
    select_reset_text_default(setupA, setupB);
    return 0;
  }
  i = 0;
  if (flagBits < slotCount)
  {
    portCount = slotCount;
    do
    {
      port = i & 255;
      if (pad_port_disconnected(port))
      {
        allPortsOk &= -(cont_port_is_connected(port, 2) != 0);
      }
      i++;
    }
    while ((i & 255) < portCount);
  }
  if ((allPortsOk & 255) != 0)
  {
    stub_noop_80084AF4();
    padInitRumblePak4();
    resetOrderSlots();
    gLeague->p10->p4->state = 5;
    root = gSelectState;
    __builtin_memcpy(((u8 *) root) + 0x1f8, &sLeagueParamsLogoEden, 9);
    select_reset_text_default(setupA, setupB);
    select_begin_reset();
  }
  else
  {
    select_reset_text_default(setupA, setupB);
    gSelectState->f28c = select_touch_first_entry;
  }
done:
  return 0;
}
