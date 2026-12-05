#include "common.h"

typedef struct { s16 x, y, z, pad; } SVec;
typedef struct { s32 x, y, z, pad; } LVec;
s32 getObjectSpeed();
s32 int_sqrt();
s32 vec3Square();
extern char gOrderState[];

typedef struct Car {
    char pad0[4];
    struct Car *next;
    char pad8[0x50];
    char *pos;      /* 0x58 */
    char pad5C[4];
    char *info;     /* 0x60 */
    char pad64[0x1C];
    char *body;     /* 0x80 */
    char pad84[8];
    char **team;     /* 0x8C */
} Car;

typedef struct {
    s32 count;
    char *team[4];
    s32 score[4];
    s32 ref28[4];
    s32 ref30[4];
    s32 progress[4];
    s32 gap[4];
    s32 rank[4];
    Car *car[4];
    s32 nLeft;
    s32 leftIdx[4];
    s32 nRight;
    s32 rightIdx[4];
    s32 rightDir[4];
} Out;

#define FIELD_S32(p, off) (*(s32 *)((char *)(p) + (off)))
#define FIELD_PTR(p, off) (*(char **)((char *)(p) + (off)))

/* Fills `out` with the cars near `me` (the car list at gOrderState+0x73F0, skipping `me`) that
 * are on our team or ahead of us on score. For each one it records team, score, rank and gap, then
 * sorts it into the left or right side list based on the cross products of the two cars' body
 * corners. */
void collectNearbyCars(Out *out, Car *me)
{
    SVec myFront, mySide, otherFront, otherSide;
    LVec gapVec;
    Car *other;
    s32 myRank;
    s32 myScore;
    char *myTeam;
    s32 idx;
    s32 frontCross, sideCross, frontDot;

    other = **(Car ***)(gOrderState + 0x73F0);
    myRank = FIELD_S32(me->info, 0x17C);
    myScore = FIELD_S32(me->info, 0x14);
    idx = 0;
    myTeam = *me->team;
    out->nLeft = 0;
    out->nRight = 0;
    out->count = 0;
    while (other != NULL) {
        if (other != me) {
            out->team[idx] = *other->team;
            out->score[idx] = FIELD_S32(other->info, 0x14);
            out->ref28[idx] = FIELD_S32(other->info, 0x28);
            out->ref30[idx] = FIELD_S32(other->info, 0x30);
            if (out->team[idx] == myTeam || out->team[idx] == FIELD_PTR(myTeam, 0x5C)) {
                myFront.x = FIELD_S32(me->body, 0x2B8) - FIELD_S32(me->body, 0x2CC);
                myFront.z = FIELD_S32(me->body, 0x2C0) - FIELD_S32(me->body, 0x2D4);
                mySide.x = FIELD_S32(me->body, 0x240) - FIELD_S32(me->body, 0x254);
                mySide.z = FIELD_S32(me->body, 0x248) - FIELD_S32(me->body, 0x25C);
                otherFront.x = FIELD_S32(other->body, 0x254) - FIELD_S32(me->body, 0x2CC);
                otherFront.z = FIELD_S32(other->body, 0x25C) - FIELD_S32(me->body, 0x2D4);
                otherSide.x = FIELD_S32(other->body, 0x2CC) - FIELD_S32(me->body, 0x254);
                otherSide.z = FIELD_S32(other->body, 0x2D4) - FIELD_S32(me->body, 0x25C);
                frontCross = myFront.x * otherFront.z - myFront.z * otherFront.x;
                sideCross = mySide.x * otherSide.z - mySide.z * otherSide.x;
                frontDot = myFront.x * otherFront.x + myFront.z * otherFront.z;
                if (out->ref28[idx] >= myScore || out->team[idx] == FIELD_PTR(myTeam, 0x5C)) {
                    out->progress[idx] = getObjectSpeed(other);
                    out->rank[idx] = FIELD_S32(other->info, 0x17C);
                    out->car[idx] = other;
                    gapVec.x = FIELD_S32(me->pos, 0xC) - FIELD_S32(other->pos, 0xC);
                    gapVec.z = FIELD_S32(me->pos, 0x14) - FIELD_S32(other->pos, 0x14);
                    vec3Square(&gapVec, &gapVec);
                    out->gap[idx] = int_sqrt(gapVec.x + gapVec.z);
                    if (((frontCross < 0) & (sideCross < 0)) && out->rank[idx] < myRank + 20 && myRank - 20 < out->rank[idx]) {
                        out->leftIdx[out->nLeft] = idx;
                        out->nLeft++;
                    }
                    if (((0 < frontCross) & (sideCross < 0)) && out->rank[idx] < myRank + 25 && myRank - 25 < out->rank[idx]) {
                        out->rightIdx[out->nRight] = idx;
                        if (frontDot < 0) {
                            out->rightDir[out->nRight] = 0;
                        } else {
                            out->rightDir[out->nRight] = 1;
                        }
                        out->nRight++;
                    }
                    idx++;
                    out->count++;
                }
            }
        }
        other = other->next;
    }
}
