#include "common.h"

typedef struct { u8 pad0[2]; u16 index; u8 pad4[12]; u8 *items; } Table;
typedef struct { u8 pad0[0x228]; s8 name_cursor; u8 pad229[0x1C]; u8 mode; u8 pad246[0x42]; void (*on_update)(void); void (*on_draw)(void); } Obj;
typedef struct { u8 pad0[0x2C]; s32 status; } Entry;
extern Obj *gSelectState;
extern u8 *gSlotState;
extern Table *gLeague;
extern void select_copy_entry_label(s32, s32);
extern void select_init_entry_handlers(s32, s32);
extern void beginNameEdit(void);
extern void draw_name_entry_wheel(void);

/* Checks the four name letters of the current record; if any is past 'Z', puts the name cursor on the first bad letter and sets the entry to status 2, otherwise sets the entry to status 3 and resets the select handlers. */
s32 validateNameEntry(s32 menu, s32 slot)
{
  s8 badCount = 0;
  s8 firstBad = -1;
  s8 i = 0;
  u8 *letters;
  u16 leagueIndex;
  u8 *items;
  Entry *record;

  gSelectState->mode = 0;
  letters = gSlotState + 0x44;
  leagueIndex = gLeague->index;
  do {
    if (letters[i * 0x28] >= 0x5B) {
      badCount++;
      if (firstBad < 0) firstBad = i;
    }
    i++;
  } while (i < 4);
  if (badCount != 0) {
    gSelectState->name_cursor = firstBad;
    select_copy_entry_label(menu, slot);
    gSelectState->on_update = beginNameEdit;
    gSelectState->on_draw = draw_name_entry_wheel;
    items = gLeague->items;
    items = *(u8 **)(items + leagueIndex * 20 + 8);
    record = *(Entry **)(items + slot * 12 + 4);
    record->status = 2;
  } else {
    items = gLeague->items;
    items = *(u8 **)(items + leagueIndex * 20 + 8);
    record = *(Entry **)(items + slot * 12 + 4);
    record->status = 3;
    select_init_entry_handlers(3, 3);
  }
  return 0;
}
