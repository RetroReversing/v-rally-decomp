#include "common.h"

typedef struct NInfo { char pad0[0x18]; u16 time; u8 idx; } NInfo;
typedef struct Node { char pad0[0xA]; u16 flags; char pad1[0x58 - 0xC]; struct Node *last; struct Node *next; char pad2[0x78 - 0x60]; NInfo *info; } Node;
typedef struct CState { char pad0[0x2C]; s32 count; char pad1[0x150 - 0x30]; Node *cur; s32 idx; char pad2[0x170 - 0x158]; s32 flag; } CState;
typedef struct CTrack { char pad0[0x2C]; Node *first; } CTrack;
typedef struct CPos { char pad0[0x2CC]; s32 x; s32 y; s32 z; } CPos;
typedef struct Car { char pad0[0x60]; CState *state; char pad1[0x80 - 0x64]; CPos *pos; char pad2[0x8C - 0x84]; CTrack *track; } Car;
typedef struct Out { Node *first; Node *cur; s32 idx; s32 count; u32 time; s32 dist; s32 cnt; s32 rate; } Out;
typedef struct Pct { s32 pct; char pad[0x2C]; } Pct;
typedef struct MinT { u32 min; char pad[0x14]; } MinT;
typedef struct Cfg { char pad0[0x16]; u16 sel; } Cfg;

extern s32 getObjectSpeed(Car *);
extern s32 int_sqrt(s32);
extern void vec3Square(s32 *, s32 *);
extern void track_sample_lookup(Node *, s32, s32 *);
extern s32 gSnapIndex;
extern MinT gSnapSpeedTable[];
extern Pct D_8009F510[];
extern Cfg *gRecords;

/* Fills the per-car position report: current checkpoint node and index, the target
 * time (scaled by the difficulty percentage when flag is 0, clamped to the table minimum),
 * the distance to that checkpoint, the rate of gain, and how many nodes behind the
 * leader are flagged. */
/* Fills the per-car position report: current checkpoint node and index, target time (scaled by the difficulty percentage when flag is 0, clamped to the table minimum), distance to that checkpoint, rate of gain, and how many nodes behind the leader are flagged. */ void fillCarPositionReport(Out *out, Car *car) {
    s32 pos[3];
    Node *first;
    s32 flag;
    s32 count;
    s32 idx;
    Node *cur;
    s32 now;
    Node *node;
    s32 steps;
    s32 lapTime;
    s32 distUnits;

    first = car->track->first;
    flag = car->state->flag;
    count = car->state->count;
    out->first = first;
    out->count = count;
    idx = car->state->idx;
    cur = car->state->cur;
    now = getObjectSpeed(car);
    if (cur == first->last || ((cur == first) & (idx < count))) {
        if (cur->next != NULL) {
            cur = cur->next;
            while (cur->info->time == 12000) {
                cur = cur->next;
            }
        }
        idx = cur->info->idx;
        car->state->idx = idx;
        car->state->cur = cur;
    }
    out->cur = cur;
    out->idx = idx;
    lapTime = cur->info->time;
    out->time = lapTime;
    if (flag == 0) {
        out->time = lapTime - lapTime * D_8009F510[gRecords->sel].pct / 100;
    }
    if (out->time < gSnapSpeedTable[gSnapIndex].min) {
        out->time = gSnapSpeedTable[gSnapIndex].min;
    }
    out->dist = 0;
    node = first;
    steps = 0;
    while (node != cur) {
        if (node->next == NULL) break;
        node = node->next;
        steps++;
    }
    if (steps < 4) {
        track_sample_lookup(cur, idx, pos);
        pos[0] -= car->pos->x;
        pos[2] -= car->pos->z;
        vec3Square(pos, pos);
        out->dist = int_sqrt(pos[0] + pos[2]);
    } else {
        out->dist = 65000;
    }
    steps = now - out->time;
    distUnits = out->dist / 128;
    distUnits += !distUnits;
    out->rate = steps / distUnits;
    node = first;
    steps = 0;
    while (node != cur) {
        if (!(node->flags & 0x800)) break;
        node = node->next;
        steps++;
    }
    out->cnt = steps;
}
