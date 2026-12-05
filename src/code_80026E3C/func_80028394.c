#include "common.h"

typedef struct { s16 x; s16 y; s16 z; } Vtx28394;
typedef union { s32 w; u16 v[2]; } XZ28394;
typedef struct { XZ28394 p; s32 pad; } XZ8_28394;
typedef struct VRNode {
    u8 pad00[0x4C];
    u32 split;
    u8 pad50[4];
    Vtx28394 *vtx;
    u8 pad58[4];
    struct VRNode *next;
    u8 pad60[0x10];
    u16 *cellMask;
    u8 pad74[0x14];
    u16 vtxCountX;
    u16 vtxCountZ;
} VRNode;
extern void crossSumPacked(s32, s32, s32, s32 *);

/* Walks the ring of terrain nodes starting at `start`. For each grid cell it looks at the four
 * corners (v00, v01, v10, v11) and clears the cell's mask bit when the cell is folded (a corner
 * orientation test fails) or, on the border rows or where the neighbour cell is already off,
 * when the two triangles are too steep or degenerate. */
void cullTrackCells(VRNode *start)
{
    XZ8_28394 v00, v01, v10, v11;
    s32 cross;
    VRNode *node;
    s32 row, col, rowCount, colCount;
    s32 zCount, i00, i01, i10, i11, cellIdx;
    s32 cullCell, needsEdgeTest;
    s32 dy, dx, dz;

    node = start;
    do {
        colCount = node->vtxCountX - 1;
        rowCount = node->vtxCountZ - 1;
        for (row = 0; row < rowCount; row++) {
            for (col = 0; col < colCount; col++) {
                i00 = (zCount = node->vtxCountZ) * col + row;
                v00.p.v[0] = node->vtx[i00].x;
                v00.p.v[1] = node->vtx[i00].z;
                i01 = i00 + 1;
                v01.p.v[0] = node->vtx[i01].x;
                v01.p.v[1] = node->vtx[i01].z;
                i10 = i00 + zCount;
                v10.p.v[0] = node->vtx[i10].x;
                v10.p.v[1] = node->vtx[i10].z;
                i11 = i10 + 1;
                v11.p.v[0] = node->vtx[i11].x;
                v11.p.v[1] = node->vtx[i11].z;
                cullCell = 0;
                needsEdgeTest = 0;
                cellIdx = col * (zCount - 1) + row;
                if (row == 0) {
                    needsEdgeTest = 1;
                } else if (row == rowCount - 1) {
                    needsEdgeTest = 1;
                } else {
                    if (node->split < row) {
                        if (node->cellMask[cellIdx + 1] == 0) {
                            needsEdgeTest = 1;
                        }
                    } else if (node->cellMask[cellIdx - 1] == 0) {
                        needsEdgeTest = 1;
                    }
                }
                if (needsEdgeTest) {
                    dy = node->vtx[i01].y - node->vtx[i00].y;
                    if (dy < 0) dy = -dy;
                    dx = (s16)v00.p.v[0] - (s16)v01.p.v[0];
                    if (dx < 0) dx = -dx;
                    dz = (s16)v00.p.v[1] - (s16)v01.p.v[1];
                    if (dz < 0) dz = -dz;
                    dx += dz;
                    if (v00.p.w == v01.p.w || dx * 5 < dy) {
                        cullCell = 1;
                    }
                    dy = node->vtx[i11].y - node->vtx[i10].y;
                    if (dy < 0) dy = -dy;
                    dx = (s16)v10.p.v[0] - (s16)v11.p.v[0];
                    if (dx < 0) dx = -dx;
                    dz = (s16)v10.p.v[1] - (s16)v11.p.v[1];
                    if (dz < 0) dz = -dz;
                    dx += dz;
                    if (v10.p.w == v11.p.w || dx * 5 < dy) {
                        cullCell = 1;
                    }
                }
                crossSumPacked(v00.p.w, v01.p.w, v10.p.w, &cross);
                if (cross < 0) cullCell = 1;
                crossSumPacked(v10.p.w, v00.p.w, v11.p.w, &cross);
                if (cross < 0) cullCell = 1;
                crossSumPacked(v11.p.w, v10.p.w, v01.p.w, &cross);
                if (cross < 0) cullCell = 1;
                crossSumPacked(v01.p.w, v11.p.w, v00.p.w, &cross);
                if (cross < 0) cullCell = 1;
                if (cullCell) {
                    node->cellMask[cellIdx] = 0;
                }
            }
        }
        node = node->next;
    } while (node != start && node != NULL);
}
