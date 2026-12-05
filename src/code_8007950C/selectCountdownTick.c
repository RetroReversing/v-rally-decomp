#include "common.h"

typedef struct ObjA
{
  u8 pad0[0x228];
  s8 state;
  u8 pad229[2];
  s8 flag;
  u8 pad22c[0x5c];
  void (*cb0)(void);
  void (*cb1)(void);
  void (*cb2)(void);
} ObjA;
typedef struct Tbl
{
  u8 b[0x10];
  u8 *base;
} Tbl;
extern ObjA *gSelectState;
extern Tbl *gLeague;
extern void *gRecords;
extern u8 textFirstPage[];
extern u8 textChampStart[];
extern void selectResetText(s32, s32);
extern void select_set_text_default(void *);
extern void records_restore_from_order(void);
extern void selectUpdateMenuFromRecords(void);
extern void selectDrawCountLabel(void);
extern void selectEmptyHook(void);
extern void hud_draw_counter_text(void);
extern void select_refresh_entry(void);
extern void rebuildCarEntryLists(void);
extern void selectRefreshEntryState(void);
extern void resetSelectView(void);

/* Steps the countdown in gSelectState and, while it runs, keeps the league entry
 * for the current record mode set to its value. When the countdown ends it
 * clears the state, sets the entry for the mode and installs the next callbacks. */
s32 selectCountdownTick(s32 arg0, s32 arg1)
{
  u32 scratch[1];
  unsigned short leagueEntryOff;
  s8 state;
  s32 recordMode;
  void *leagueBase;
  state = gSelectState->state;
  leagueEntryOff = gLeague->b[3] * 20;
  if (state != 0)
  {
    gSelectState->state = --state;
    selectResetText(arg0, arg1);
    gSelectState->cb0 = rebuildCarEntryLists;
    gSelectState->cb1 = selectRefreshEntryState;
    gSelectState->cb2 = resetSelectView;
    recordMode = *((u16 *) (((u8 *) gRecords) + 30));
    switch (recordMode)
    {
      case 0:
        leagueBase = gLeague->base;
        *((s32 *) (((u8 *) (*((void **) ((((u8 *) leagueBase) + leagueEntryOff) + 4)))) + 20)) = 5;
        break;

      case 1:

      case 2:

      case 3:

      case 4:
        leagueBase = gLeague->base;
        *((s32 *) (((u8 *) (*((void **) ((((u8 *) leagueBase) + leagueEntryOff) + 4)))) + 20)) = 5;
        break;

      case 5:
        leagueBase = gLeague->base;
        *((s32 *) (((u8 *) (*((void **) ((((u8 *) leagueBase) + leagueEntryOff) + 4)))) + 20)) = 7;
        break;

    }

  }
  else
  {
    gSelectState->state = 0;
    gSelectState->flag = -1;
    recordMode = *((u16 *) (((u8 *) gRecords) + 30));
    switch (recordMode)
    {
      case 1:

      case 2:

      case 3:

      case 4:
        leagueBase = gLeague->base;
        *((s32 *) (((u8 *) (*((void **) ((((u8 *) leagueBase) + leagueEntryOff) + 4)))) + 20)) = 0;
        select_set_text_default(textFirstPage);
        gSelectState->cb0 = selectEmptyHook;
        gSelectState->cb1 = hud_draw_counter_text;
        break;

      case 0:
        leagueBase = gLeague->base;
        *((s32 *) (((u8 *) (*((void **) ((((u8 *) leagueBase) + leagueEntryOff) + 4)))) + 20)) = 0;
        select_set_text_default(textFirstPage);
        gSelectState->cb0 = selectUpdateMenuFromRecords;
        gSelectState->cb1 = selectDrawCountLabel;
        break;

      case 5:
        leagueBase = gLeague->base;
        *((s32 *) (((u8 *) (*((void **) ((((u8 *) leagueBase) + leagueEntryOff) + 4)))) + 20)) = 1;
        select_set_text_default(textChampStart);
        gSelectState->cb0 = select_refresh_entry;
        records_restore_from_order();
        break;

    }

  }
  return 0;
}
