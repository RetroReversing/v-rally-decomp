#include "common.h"

/* Returns the first object in the list at gOrderState+0x72FC whose key equals the argument, or 0. */ struct N { int p0; struct N *next; int p8; int key; };
extern char gOrderState[];
struct N *findObjectById(int arg0) { struct N *p = **(struct N ***)(gOrderState + 0x72FC); for (; p; p = p->next) { if (p->key == arg0) return p; } return 0; }
