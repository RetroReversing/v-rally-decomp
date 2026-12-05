#include "common.h"

typedef struct { u8 pad[6]; u16 type; } Cmd;
typedef struct { u8 pad[0x20]; u32 count; Cmd cmds[1]; } Sub;
typedef struct { u8 pad[8]; Sub *sub; u8 pad2[0x2C]; } Entry;
typedef struct { u8 pad[0x20]; u16 n; u8 pad2[0x1A]; Entry e[1]; } Mgr;
typedef void (*CmdFn)(Entry *, s32);
void heapFreeBlock(Sub *);
s32 memset();
extern CmdFn gCmdHandlers[];
extern s8 gStreamReady;
extern char gGameState[];

/* Runs every command in each entry's command list (each command calls the
   handler at gCmdHandlers[type], passing the entry and arg1), frees each list, then
   clears the entry count and the 0x460-byte area at gGameState+0x6C0C. */
/* Runs every command in each entry's command list (each command calls the handler at gCmdHandlers[type], passing the entry and cmdArg), frees each list, then clears the entry count and the 0x460-byte area at gGameState+0x6C0C. */ void runEntryCommands(Mgr *mgr, s32 cmdArg)
{
  s32 i;
  u32 j;
  Cmd *cmd;
  Entry *entry;
  for (i = 0; i < mgr->n; i++) {
    entry = &mgr->e[i];
    cmd = entry->sub->cmds;
    for (j = 0; j < entry->sub->count; j++, cmd++)
      (*(CmdFn *)((u8 *)gCmdHandlers + (cmd->type << 2)))(entry, cmdArg);
    heapFreeBlock(entry->sub);
  }
  mgr->n = 0;
  memset(gGameState + 0x6C0C, 0, 0x460);
  gStreamReady = 0;
}
