#include "common.h"

typedef struct Node { char pad0[4]; struct Node *child; char pad8[0x28]; struct Node *at30; char pad34[0x14]; s32 *at48; char pad4c[0x10]; struct Node *at5c; char pad60[0xc]; s32 value; } Node;
typedef struct Entry { char pad[8]; u16 flags,state,other; char rest[54]; } Entry;
extern Entry *gSlotTable;
extern char *gRecords;
void setNodeFlags(Node *, int);

/* Marks the slot of the node's current record: when the record mode is 0 and
 * the flag is 1, and the slot entry has flag 0x200 set, the child node gets
 * flag 16 and its two sub-nodes get the value 1, and the slot is cleared
 * and set to state 4. */
/* Claims the slot for the node's current record: in record mode 0 with flag 1, if the slot entry has bit 0x200, the child node gets flag 16, its two sub-nodes get value 1, and the slot is cleared and set to state 4. */ void claimSlotForNode(Node *node) {
    Node *parent;
    s32 recordFlag;
    u32 slotIndex;
    if (*(u16 *)(gRecords + 0x1e) == 0) {
        recordFlag = *(u16 *)(gRecords + 0x1a);
        if (recordFlag == 1) {
            slotIndex = *((u8 *)node->at48 + 3);
            if (slotIndex < 5) {
                char *base;
                Entry *entry;
                base = (char *)gSlotTable;
                base += slotIndex * 68;
                entry = (Entry *)base;
                if (entry->flags & 0x200) {
                    Entry *slot;
                    parent = node;
                    node = node->child;
                    setNodeFlags(node, 16);
                    node->at5c->value = recordFlag;
                    node->at30->value = recordFlag;
                    slot = gSlotTable;
                    entry = slot + *parent->at48;
                    entry->other = 0;
                    slot += *parent->at48;
                    slot->state = 4;
                }
            }
        }
    }
}
