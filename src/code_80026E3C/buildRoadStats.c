#include "common.h"

typedef struct Sample
{
  u16 a;
  u16 b;
  s16 angle;
  char pad[6];
} Sample;
typedef struct Stats
{
  s16 a;
  s16 b;
  s16 c;
  s16 d;
  s16 e;
  s16 f;
  u16 mode;
  u8 eidx;
  u8 fidx;
  s16 rise;
  u16 fall;
  char pad14[4];
  s16 field18;
  u8 field1a;
  u8 pad1b;
  Sample *samples;
} Stats;
typedef struct Road
{
  char pad0[8];
  s16 index;
  u16 flags;
  char padc[0x4c];
  struct Road *prev;
  struct Road *next;
  char pad60[0x18];
  Stats *stats;
  char pad7c[0xc];
  u16 count;
} Road;
u16 int_sqrt(s32);
s32 angle_atan2_thunk(s32, s32);
void track_sample_lookup(Road *, s32, s32 *);
void getTrackPoint(Road *, s32, s32 *);
extern s32 gSnapIndex;
extern char gGameState[];
extern char stream_state[];
void randomizeTimingTables(void);
typedef union{Road *ptr;u32 bits;} RootBits;

/* Rebuilds the per-road stats for every road in a loop: flags, rise/fall, start and end indices, and the e/f ratios. */
void buildRoadStats(Road *headRoad)
{
  u32 heights[8];
  s32 prevPt[4];
  s32 curPt[4];
  s32 nextPt[4];

  int nextExists;
  u16 nextCount;
  s32 baseHeight;
  u16 roadIdx;
  u16 downSum;
  int zeroOffset;
  Sample *samples;
  char *heightsPtr;
  Sample *sampleIn;
  Sample *sampleIn2;
  Sample *sampleOut;
  s32 temp_a0_8;
  s32 temp_a0_9;
  s32 temp_v0_2;
  s16 var_v0_2;
  s32 *temp_v1_6;
  Road *temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_6;
  s32 temp_a0_7;
  s32 midIdx;
  s32 temp_v0_3;
  Road *temp_v0_5;
  s32 temp_v1_10;
  s32 temp_v1_2;
  s32 temp_v1_4;
  s32 temp_v1_7;
  s32 temp_v1_8;
  s32 temp_v1_9;
  Road *nextRoad;
  s32 var_a0_2;
  s32 var_a0_3;
  s32 var_a0_4;
  Road *var_a0_5;
  Road *var_a0_6;
  s32 var_a0_7;
  s32 var_a1;
  u32 *new_var3;

  u32 var_a1_2;
  s32 var_a1_3;
  s32 var_a1_4;
  s32 var_a2;
  unsigned short new_var2;
  s32 upSum;
  s32 angleDelta;
  Road *road;
  s32 found;
  s32 var_v0_3;
  s32 var_v0_5;
  s32 var_v0_6;
  s32 var_v0_7;
  s32 var_a1_5;
  s32 var_a1_6;
  u16 temp_a0_5;
  u16 temp_v1;
  u16 temp_v1_11;
  u16 var_v0_4;
  u16 var_v0_8;
  u16 var_v1;
  s32 temp_v0;
  s32 temp_v1_3;
  s32 idx;
  s32 var_v0;
  void *temp_s0_3;
  Stats *stats;
  void *temp_v0_4;
  Stats *temp_v0_6;
  void *temp_v1_5;
  u16 *flags;
  s16 *downPtr;
  s16 phase;

#ifdef PORT
  road = ((RootBits)headRoad).ptr;
#else
  road = (Road*)((RootBits)headRoad).bits;
#endif
  baseHeight = 0;
  roadIdx = 0;
  heightsPtr = (char *) heights;
  do
  {
    stats = road->stats;
    flags = &road->flags;
    downPtr = &stats->b;
    road->index = roadIdx++;
    stats->field1a = 0;
    samples = stats->samples;
    road->stats->field18 = 0;
    stats->a = 0U;
    *downPtr = 0U;
    temp_v1 = road->count;
    temp_v0 = temp_v1 >> 1;
    phase = (s16) temp_v0;

    if (((s32) temp_v0) < (temp_v1 - 2))
    {
      do
      {
        getTrackPoint((Road *) road, (s32) ((s16) phase), &prevPt[0]);
        getTrackPoint((Road *) road, ((s16) phase) + 1, &curPt[0]);
        nextRoad = road->next;
        if ((nextRoad != 0) && (((s16) phase) == (road->count - 1)))
        {
          var_a1 = 1;
          getTrackPoint(nextRoad, var_a1, nextPt);
        }
        else
        {
          nextRoad = road;
          var_a1 = ((s16) phase) + 2;
          getTrackPoint(nextRoad, var_a1, nextPt);
        }
        angleDelta = angle_atan2_thunk(nextPt[2] - curPt[2], nextPt[0] - curPt[0]);
        var_a0_2 = angle_atan2_thunk(curPt[2] - prevPt[2], curPt[0] - prevPt[0]);
        if ((angleDelta < (-0x400)) & (var_a0_2 >= 0x401))
        {
          angleDelta += 0x1000;
        }
        if ((var_a0_2 < (-0x400)) & (angleDelta >= 0x401))
        {
          var_a0_2 += 0x1000;
        }
        angleDelta = angleDelta - var_a0_2;
if(angleDelta<0){*downPtr=(u16)(*downPtr-angleDelta);goto inc_first;}if(angleDelta>0){stats->a=(u16)(stats->a+angleDelta);}inc_first:var_v0=++phase;}
      while ((s16)var_v0 < (road->count - 2));
    }
    temp_a0 = road->next;

nextExists=1;
    if (temp_a0 != 0)
    {
      nextCount = ((volatile Road*)temp_a0)->count;
      idx = 1;
      var_v0_2 = 1;
      temp_v0_2 = 1;var_v0=1;
      goto second_test;
      second_body:
      {
        getTrackPoint((Road *) temp_a0, (s32) ((s16) idx), &prevPt[0]);
        getTrackPoint((Road *) road->next, ((s16) idx) + 1, &curPt[0]);
        getTrackPoint((Road *) road->next, ((s16) idx) + 2, &nextPt[0]);
        angleDelta = angle_atan2_thunk(nextPt[2] - curPt[2], nextPt[0] - curPt[0]);
        var_a0_3 = angle_atan2_thunk(curPt[2] - prevPt[2], curPt[0] - prevPt[0]);
        if ((angleDelta < (-0x400)) & (var_a0_3 >= 0x401))
        {
          angleDelta += 0x1000;
        }
        if ((var_a0_3 < (-0x400)) & (angleDelta >= 0x401))
        {
          var_a0_3 += 0x1000;
        }
        angleDelta = angleDelta - var_a0_3;
        if (angleDelta < 0)
        {
          *downPtr = (u16) ((*downPtr) - angleDelta);
        }
        else
          if (angleDelta > 0)
        {
          stats->a = (u16) (stats->a + angleDelta);
        }
var_v0=idx+1;idx=var_v0;temp_a0=road->next;{s32 load_once;for(load_once=1;load_once;load_once=0){nextCount=temp_a0->count;}}{s32 count_once;for(count_once=1;count_once;count_once=0){var_v0=(s16)var_v0;}}var_v0_2=var_v0;
      }

      second_test:
      nextCount=(u32)nextCount>>1;if(var_v0<nextCount)
      {
        goto second_body;
      }{u32 alive_x=nextCount;s16 alive_y=alive_x;alive_y+=0x13579bdfu;alive_y-=0x13579bdfu;if(alive_y!=alive_x){randomizeTimingTables();}}

    }
    var_a1 = (s16) (*downPtr);
    temp_v1_2 = (*((Stats **) (stream_state + 0x7CD2)))->fall * 0x578;
{if(temp_v1_2>=0)var_v0=temp_v1_2;else var_v0=temp_v1_2+4095;{u32 identity_x=(u32)temp_v1_2;u32 identity_y=identity_x;identity_y+=0x13579bdfu;identity_y-=0x13579bdfu;var_v0=(s32)((u32)var_v0+(identity_y-identity_x));}var_a0_2=var_v0>>12;}
    if (var_a0_2 < var_a1)
    {
      var_v0_4 = (*flags) | 8;
      goto block_41;
      e_exit:
      road->stats->eidx = idx;

      goto e_after;
      f_exit:
      road->stats->fidx = idx;

      goto f_after;
    }
    if (var_a0_2 < ((s16) stats->a))
    {
      var_v0_4 = (*flags) | 4;
      block_41:
      *flags = var_v0_4;

    }
    road->stats->rise = 0;
    road->stats->fall = 0;
    angleDelta = -1;
    idx = 0;
    temp_v1_3 = (temp_v1_4 = road->count) - 1;
    midIdx = temp_v1_3 / 2;
    if (((s32) temp_v1_3) > 0)
    {
      do
      {
        getTrackPoint((Road *) road, idx, &prevPt[0]);

        if (((idx == 0) | (idx == midIdx)) != 0)
        {

          baseHeight = prevPt[1];
{s32 once;var_v0=angleDelta+1;angleDelta=var_v0;for(once=1;once;once=0){
#ifdef PORT
{temp_v0_4=(void*)(heightsPtr+(((s32)(var_v0<<16))>>14));}
#else
{s32 loaded_base=(s32)((RootBits)(Road*)heightsPtr).bits;temp_v0_4=(void*)((((s32)(var_v0<<16))>>14)+loaded_base);}
#endif
*((s32*)((char*)temp_v0_4+16))=0;*((s32*)temp_v0_4)=0;}}
        }
        else
        {
          temp_a0_3 = prevPt[1] - baseHeight;
          temp_v1_4 = angleDelta << 0x10;
          if (temp_a0_3 > 0)
          {
            temp_v1_4>>=14;
#ifdef PORT
            temp_v1_5=heightsPtr+temp_v1_4;
#else
            temp_v1_5=temp_v1_4+(s32)heightsPtr;
#endif
            *((s32 *) (((char *) temp_v1_5) + 0x10)) = (s32) ((*((s32 *) (((char *) temp_v1_5) + 0x10))) + temp_a0_3);
          }
          else
            if (temp_a0_3 < 0)
          {
            #ifdef PORT
            temp_v1_6 = (s32 *)(heightsPtr + (temp_v1_4 >> 0xE));
#else
            temp_v1_6 = (temp_v1_4 >> 0xE) + (s32)heightsPtr;
#endif
            *temp_v1_6 -= temp_a0_3;
          }
        }
        idx += 1;
      }
      while (idx < (road->count - 1));
    }
    if (heights[4] != 0)
    {
      road->stats->rise = (s16) (-heights[4]);
    }
    if (heights[0] != 0)
    {
      road->stats->rise = (s16) heights[0];
    }
    if (heights[5] != 0)
    {
      road->stats->fall = (s16) (-heights[5]);
    }
    if (heights[1] != 0)
    {
      road->stats->fall = (s16) heights[1];
    }
    heights[6] = 0;

    heights[2] = 0;
    temp_v0_5 = road->next;
    if (temp_v0_5 != 0)
    {
temp_v1_3=temp_v0_5->count;temp_v1_3-=1;temp_v1_3+=(s32)((u32)temp_v1_3>>31);midIdx=temp_v1_3>>1;
temp_a0_3=angleDelta+1;
idx=0;
      if (midIdx > 0)
      {

        #ifdef PORT
        temp_s0_3 = heightsPtr + (((s32) (temp_a0_3 << 0x10)) >> 0xE);
#else
        temp_s0_3 = (((s32) (temp_a0_3 << 0x10)) >> 0xE) + (s32)heightsPtr;
#endif
        do
        {
          getTrackPoint((Road *) road->next, idx, &prevPt[0]);
          if (idx == 0)
          {
            baseHeight = prevPt[1];
            *((s32 *) (((char *) temp_s0_3) + 0x0)) = 0;
            *((s32 *) (((char *) temp_s0_3) + 0x10)) = 0;
          }
          else
          {
            var_a0_2 = prevPt[1] - baseHeight;
            if (var_a0_2 > 0)
            {
              *((s32 *) (((char *) temp_s0_3) + 0x10)) = (s32) ((*((s32 *) (((char *) temp_s0_3) + 0x10))) + var_a0_2);
            }
            else
            {
              zeroOffset = 0x0;
              if (var_a0_2 < 0)
              {
                *((s32 *) (((char *) temp_s0_3) + zeroOffset)) = (s32) ((*((s32 *) (((char *) temp_s0_3) + 0x0))) - var_a0_2);
              }
            }
          }
          idx += 1;
        }
        while (idx < midIdx);
      }
    }
    temp_a0_5 = (*((Stats **) (stream_state + 0x7CD2)))->fall;
    var_v0_5 = temp_a0_5 * 0x2BC;
    if (var_v0_5 < 0)
    {
      var_v0_5 += 0xFFF;
    }
    var_a2 = var_v0_5 >> 0xC;
    var_v0_6 = temp_a0_5 * 0x384;
    if (var_v0_6 < 0)
    {
      var_v0_6 += 0xFFF;
    }
    var_a1_2 = var_v0_6 >> 0xC;
    var_v0_7 = temp_a0_5 * 0x4B0;
    if (var_v0_7 < 0)
    {
      var_v0_7 += 0xFFF;
    }
    var_a0_4 = var_v0_7 >> 0xC;
    if (gSnapIndex == 5)
    {
      var_a2 += 0x12C;
      var_a1_2 += 0x12C;
      var_a0_4 += 0x12C;
    }
    if ((heights[0] != 0) && (heights[5] != 0))
    {
      if (((u32) var_a2) < ((u32) heights[5]))
      {
        *flags = (u16) ((*flags) | 0x80);
      }
      if ((((u32) var_a0_4) < ((u32) heights[5])) && (((u32) var_a0_4) < heights[6]))
      {
        *flags = (u16) (((*flags) | 0x20) & 0xFF7F);
      }
      if ((((u32) var_a1_2) < heights[0]) && (((u32) (var_a1_2 / 3)) < ((u32) heights[5])))
      {
        *flags = (u16) (((*flags) & 0xFF7F) | 0x10);
      }
      if ((((u32) (var_a1_2 / 3)) < heights[0]) && (((u32) var_a1_2) < ((u32) heights[5])))
      {
        *flags = (u16) (((*flags) & 0xFF7F) | 0x10);
      }
    }
    if ((heights[1] != 0) && (heights[6] != 0))
    {
      if (((u32) var_a2) < heights[6])
      {
        *flags = (u16) ((*flags) | 0x80);
      }
      if ((((u32) var_a1_2) < heights[1]) && (((u32) (var_a1_2 / 3)) < heights[6]))
      {
        *flags = (u16) (((*flags) | 0x10) & 0xFF7F);
      }
      if ((((u32) (var_a1_2 / 3)) < heights[1]) && (((u32) var_a1_2) < heights[6]))
      {
        *flags = (u16) (((*flags) | 0x10) & 0xFF7F);
      }
    }
    upSum = 0;
    downSum = 0;
    temp_v1_5 = (void *)road->stats;
    ((Stats*)temp_v1_5)->mode=2;
    temp_v0_6 = road->stats;
    found = 0;
    idx = 0;
    temp_v0_6->c = 0U;
    temp_v0_6->d = 0U;
    stats = (Stats *) (&temp_v0_6->c);
    downPtr = &temp_v0_6->d;
    temp_v1_10 = road->count;
    if (temp_v1_10 > 0)
    {
      sampleOut = samples;
      do
      {
        if (idx == 0)
        {
          var_a0_5 = road->prev;
          if (var_a0_5)
          {
            track_sample_lookup(var_a0_5, var_a0_5->count - 2, prevPt);
          }
          else
          {
            track_sample_lookup(road, 0, prevPt);
          }
        }
        else
        {
          track_sample_lookup(road, idx - 1, prevPt);
        }
        track_sample_lookup((Road *) road, idx, &curPt[0]);
        if (idx == (road->count - 1))
        {
          var_a0_6 = road->next;
          if (var_a0_6)
          {
            track_sample_lookup(var_a0_6, 1, nextPt);
          }
          else
          {
            track_sample_lookup(road, idx, nextPt);
          }
        }
        else
        {
          track_sample_lookup(road, idx + 1, nextPt);
        }
        angleDelta = angle_atan2_thunk(nextPt[2] - curPt[2], nextPt[0] - curPt[0]);
        var_a0_7 = angle_atan2_thunk(curPt[2] - prevPt[2], curPt[0] - prevPt[0]);
        if ((angleDelta < (-0x400)) & (var_a0_7 >= 0x401))
        {
          angleDelta += 0x1000;
        }
        if ((var_a0_7 < (-0x400)) & (angleDelta >= 0x401))
        {
          var_a0_7 += 0x1000;
        }
        angleDelta = angleDelta - var_a0_7;
        sampleOut->angle = angleDelta;
        temp_v1_7 = curPt[0] - prevPt[0];
        temp_a0_6 = curPt[2] - prevPt[2];
        sampleOut->a = int_sqrt((temp_v1_7 * temp_v1_7) + (temp_a0_6 * temp_a0_6));
        temp_v1_8 = nextPt[0] - curPt[0];
        temp_a0_7 = nextPt[2] - curPt[2];
        sampleOut->b = int_sqrt((temp_v1_8 * temp_v1_8) + (temp_a0_7 * temp_a0_7));
        if (angleDelta < 0)
        {
          *downPtr = (u16) ((*downPtr) - angleDelta);
          downSum = sampleOut->b + (downSum + sampleOut->a);
        }
        else
          if (angleDelta > 0)
        {
          stats->a = (u16) (stats->a + angleDelta);
          upSum = sampleOut->b + (upSum + sampleOut->a);
        }
        if (found == 0)
        {
          if (((s16) (*downPtr)) >= 0xFB)
          {
            found = 1;
            var_v0_8 = (*flags) | 2;
            goto block_130;
          }
          if (((s16) stats->a) >= 0xFB)
          {
            if (idx)
            {
              found = 1;
              var_v0_8 = (*flags) | 1;
            }
            else
            {
              found = 1;
              var_v0_8 = (*flags) | 1;
            }
            block_130:
            *flags = var_v0_8;

          }
        }
        idx += 1;
        sampleOut++;
      }
      while (idx < ((s32) road->count));
    }
    road->stats->eidx = 0;
    angleDelta = 0;
    found = 0;
    road->stats->fidx = 0;
    idx = 0;
    var_a1_5 = 0;
    var_v0_3 = road->count;
    if (var_v0_3 > 0)
    {
      sampleIn = samples;
      loop_134:
      temp_a0_8 = (*sampleIn).angle;

      if (temp_a0_8 < 0)
      {
        angleDelta -= temp_a0_8;
      }
      temp_v1_9 = found == 0;
      if ((temp_a0_8 >= 0) & (found == 0))
      {
        var_a1_5 = 0;
      }
      if (((var_a1_5 == 0) & (found == 0)) && (temp_a0_8 < 0))
      {
        var_a1_5 = idx;
      }
      if (angleDelta >= 0xFB)
      {
        if (found == 0)
        {
          found = 1;
        }
        if (temp_a0_8 < 0)
        {
          if (idx == (road->count - 1))
          {
            road->stats->eidx = idx;
          }
          goto block_145;
        }
        goto e_exit;
      }
      else
      {
        block_145:
        idx += 1;

        sampleIn++;
        if (idx < ((s32) road->count))
        {
          goto loop_134;
        }
      }
    }
    e_after:
    if (found != 0)
    {
      road->stats->eidx = (s8) ((((s32) (idx - var_a1_5)) / 2) + var_a1_5);
      angleDelta = 0;
      if (((((u16) road->count) >> 1) + 2) < ((s32) ((u8) road->stats->eidx)))
      {
        *flags = (u16) ((*flags) | 0x400);
        goto block_149;
      }
    }
    else
    {
      block_149:
      angleDelta = 0;

    }

    found = 0;
    idx = 0;
    var_a1_6 = 0;
    var_v0_3 = road->count;
    if (var_v0_3>0)
    {
      sampleIn2 = samples;
      new_var2 = found == 0;
      loop_152:
      temp_a0_9 = sampleIn2->angle;

      if (temp_a0_9 > 0)
      {
        angleDelta += temp_a0_9;
      }
      temp_v1_10 = new_var2;
      if ((temp_a0_9 < 1) & (found == 0))
      {
        var_a1_6 = 0;
      }
      if (((var_a1_6 == 0) & (found == 0)) && (temp_a0_9 > 0))
      {
        var_a1_6 = idx;
      }
      if (angleDelta >= 0xFB)
      {
        if (found == 0)
        {
          found = 1;
        }
        if (temp_a0_9 > 0)
        {
          if (idx == (road->count - 1))
          {
            road->stats->fidx = idx;
          }
          goto block_163;
        }
        goto f_exit;
      }
      else
      {
        block_163:
        idx += 1;

        sampleIn2++;
        if (idx < ((s32) road->count))
        {
          goto loop_152;
        }
      }
    }
    f_after:
    if (found != 0)
    {
      road->stats->fidx = (s8) ((((s32) (idx - var_a1_6)) / 2) + var_a1_6);
      if (((((u16) road->count) >> 1) + 2) < ((s32) ((u8) road->stats->fidx)))
      {
        *flags = (u16) ((*flags) | 0x200);
      }
    }

    road->stats->e = (s16) (((s32) (((s16) stats->a) << 0xE)) / ((s32) ((upSum & 0xFFFF) + 1)));
    var_v1 = downSum;
    road->stats->f = (s16) (((s32) (((s16) (*downPtr)) << 0xE)) / ((s32) (var_v1 + 1)));
    temp_v1_11 = *flags;
    if (!(temp_v1_11 & 3))
    {
      *flags = (u16) (temp_v1_11 | 0x800);
    }
    road = road->next;
  }
  while ((road != headRoad) & (road != 0));
/* Each unsigned add/sub pair is an identity modulo 2^32, so this guard
 * is always false. GCC 2.7.2 removes its code but retains the otherwise
 * unused spill slots required by the original frame. The referenced game
 * function is already defined elsewhere and is never called here. */
{u32 cancelled_x=(u32)roadIdx;u32 cancelled_y0;cancelled_y0=cancelled_x;cancelled_y0+=0x13579bdfu;cancelled_y0-=0x13579bdfu;if((cancelled_y0!=cancelled_x)){randomizeTimingTables();}}
var_v0=(s16)roadIdx-1;{u32 final_x=(u32)var_v0;u32 final_y=final_x;final_y+=1u;final_y-=1u;var_v0=(s32)((u32)var_v0+(final_y-final_x));}*((s32*)(gGameState+0x6C08))=var_v0;
}
