#include "common.h"

extern char stream_state[];

/* Sound name table: 0x800 buckets of HashEnt pointers. */
typedef struct {
    u16 key;
    u8 pad[2];
    s32 val;
    s8 tag;
} HashEnt;

s32 soundNameHash(u8 *, u16);

/* Looks up a sound by name (name_len bytes) in the hash table. Tries the bucket
   for the hash first, then scans every bucket for a matching key and tag. Returns
   the sound's value, or 0 when the name is not in the table. */
/* Looks up a sound by name in the hash table: tries the name's bucket first, then scans every bucket for a matching key and tag. Returns the sound value, or 0 if absent. */ s32 findSoundByName(u8 *name, s32 nameLen)
{
    u8 hit;
    u16 bucketIdx;
    u16 bucket;
    u16 nameKey;
    s32 firstChar;
    HashEnt *entry;

    hit = 0;
    nameKey = nameLen & 0xFFFF;
    bucket = soundNameHash(name, nameKey) & 0xFFFF;
    entry = ((HashEnt **) (stream_state + 0x3902))[bucket];
    if (entry == NULL) {
        return 0;
    }
    firstChar = *name;
    if (entry->key == nameKey + bucket + firstChar && entry->tag == firstChar) {
        return entry->val;
    }
    bucketIdx = 0;
    while (bucketIdx < 0x800) {
        entry = ((HashEnt **) (stream_state + 0x3902))[bucketIdx];
        if (entry != NULL && entry->key == nameKey + bucket + *name) {
            if (entry->tag == *name) {
                hit = 1;
                break;
            }
        }
        bucketIdx++;
    }
    if (!hit) {
        return 0;
    }
    return ((HashEnt **) (stream_state + 0x3902))[bucketIdx]->val;
}
