#include "common.h"

s32 writeRenderVertices();
s32 expandVertexRecords();

/* Walks count 8-byte records starting at rec. Each record's type (u16 at +6) selects the
 * handler: 0x1A goes to writeRenderVertices, 0x1E to expandVertexRecords. Unknown types are skipped. */
void dispatchVertexRecords(s32 ctx, void *rec, s32 arg2, s32 arg3, s32 count)
{
    u16 type;
    s32 i;
    u16 t;

    if (count != 0)
    {
        for (i = 0; i < count; i++)
        {
            type = *((u16 *) (((char *) rec) + 6));
            t = type;
            switch (t)
            {
                case 0x1A:
                    writeRenderVertices(ctx, rec, arg2, arg3);
                    break;

                case 0x1E:
                    expandVertexRecords(ctx, rec, arg2, arg3);
                    break;

            }

            rec = ((char *) rec) + 8;
        }

    }
}
