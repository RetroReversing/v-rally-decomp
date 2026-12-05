#include "common.h"

extern char gStreamList[];
s32 pool_alloc_cleared_node(void);
extern char D_8009A552[];

/* Allocates the stream head node and stores its pointer at ((char *)&gStreamList) (the stream state). */
/* Allocates a cleared node and stores it as the stream head in gStreamList. */ void streamAllocHeadNode(void)
{
    *(s32 *)(((char *)&gStreamList)) = pool_alloc_cleared_node();
}
