#include "common.h"

void *dispatch_name_handler();
s32 str_len();
s32 str_ncat();
extern char sNameSuffix[];
extern char gOrderState[];
extern char stream_state[];
extern s32 viewDrawShadedBarCmd;

/* Appends the object's name at +0x4C to sNameSuffix, links the object's handler node (from the
 * stream state's handler table) into the order state, and sets flag 0xC0 in the node's +0x80
 * word, with its +0x88 field pointing at viewDrawShadedBarCmd. */
void objSetupNamedNode(s32 *obj)
{
    char *name;
    s32 len;
    void *table;
    void *node;
    s32 flags;

    name = (char *)obj + 0x4C;
    len = str_len(name);
    str_ncat(name, sNameSuffix, len);
    table = *(void **)(stream_state + 0x5A82);
    node = dispatch_name_handler(*(char **)((char *)table + 0x10), obj);
    flags = *(s32 *)((char *)node + 0x80);
    *(void **)(gOrderState + 0x8A28) = node;
    *(s32 **)((char *)node + 0x88) = &viewDrawShadedBarCmd;
    flags |= 0xC0;
    *(s32 *)((char *)node + 0x80) = flags;
}
