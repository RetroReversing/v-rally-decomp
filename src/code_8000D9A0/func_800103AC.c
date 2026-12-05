#include "common.h"

void *registryFindEntry();
void *poolAllocNode();

/* Looks up the registry entry named by nameArg + 0xE4. If it exists, allocates a 0x90-byte
 * object for owner, hands it to the entry's handler, then copies four words of state
 * from offset 0x10 to offset 0x20. */
void objSpawnFromRegistry(s32 owner, s32 nameArg)
{
    u32 i;
    unsigned int copied;
    void *entry;
    void *obj;

    entry = registryFindEntry(nameArg + 0xE4);
    if (entry == NULL)
    {
        goto done;
    }
    obj = poolAllocNode(owner, 0x90);
    *((s32 *) (((char *) obj) + 0xC)) = (s32) (*((s32 *) (((char *) entry) + 8)));
    *((s32 *) (((char *) obj) + 0x6C)) = owner;
    (*((s32 (**)(void *, s32)) (((char *) entry) + 4)))(obj, nameArg);
    i = 0;
    loop:
    i += 1;

    *((s32 *) (((char *) obj) + 0x20)) = (s32) (copied = *((s32 *) (((char *) obj) + 0x10)));
    obj += 4;
    if (i < 4U)
    {
        goto loop;
    }
    done:
    return;
}
