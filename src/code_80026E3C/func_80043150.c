#include "common.h"

extern int gRaceState;
extern unsigned int D_800AE44C;
extern float gSpeedAccum;
extern signed char D_800C8120;
s32 view_gfx_setup();
s32 getCounterValue();
void *list_find_node(void **, u8 *);
s32 obj_list_run_stages();
s32 MapTypeCode();
s32 carUpdateInputState();
s32 controllerUpdatePortSlots();
s32 queueVoiceRecordWithLevel();
void *findObjectById();
s32 activateStreamEntry();
long race_reset();
s32 race_set_running();
s32 initObjectRectSet();
s32 releaseNamedRectSet();
s32 raceObjSetupOnce();
s32 list_for_each();
s32 nodeListForEach();
s32 input_clear_flags();
s32 start_track_voices();
s32 voicesSetIdleParams();
s32 voicesSetIdleValue();
extern s32 gPadFlags;
extern void *gRecords;
extern s32 gRaceFlags;
extern s32 gSelectStepConfirmed;
extern char D_800A4DF4[];
extern char sDirectKey[];
extern char gGameState[];
extern char gOrderState[];
extern char stream_state[];
extern s32 setNodeFlags;
extern s32 objResetStreamNodes;
typedef struct { unsigned char pad_0[4]; void * field_4; unsigned char pad_8[12]; int field_14; unsigned char pad_18[48]; void * field_48; unsigned char pad_4C[32]; void * field_6C; } __repair_record_var_s2;
/* Per-frame race update for one car: sets its state bits, advances the race state (countdown, finish and reset handling) and sets camera and object pointers. */
void race_update_car(void *arg0, void *arg1)
{
  s32 temp_a0;
  s32 var_a0_2;
  s32 var_a1;
  s32 var_s3;
  s32 var_s5;
  u32 temp_v1_3;
  u32 temp_v1_5;
  char *new_var2;
  s32 var_s1;
  u32 temp_a0_2;
  u8 temp_v0_2;
  int new_var;
  u8 temp_v0_3;
  u8 temp_v1;
  u8 temp_v1_2;
  u8 var_s4;
  void *temp_a2;
  void *temp_v0;
  void *temp_v0_10;
  void *temp_v0_4;
  void *temp_v0_5;
  void *temp_v0_6;
  void *temp_v0_7;
  void *temp_v0_8;
  void *temp_v0_9;
  void *temp_v1_4;
  void *var_a0;
  void *var_s0;
  void *var_s2;
  var_s2 = arg0;
  var_s0 = arg1;
  temp_a2 = ((__repair_record_var_s2*)var_s2)->field_6C;
  var_s4 = *((u8 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0xF));
  var_s5 = *((s32 *) (((char *) temp_a2) + 0x10));
  input_clear_flags(*((u8 *) (((char *) (((__repair_record_var_s2*)var_s2)->field_48)) + 3)), 1);
  if (gRaceState != 1)
  {
    if (!((((__repair_record_var_s2*)var_s2)->field_14) & 0x200))
    {
      temp_v0 = findObjectById((var_s4 * 2) + 2);
      *((void **) (stream_state + 0x7CD6)) = temp_v0;
      releaseNamedRectSet(temp_v0);
    }
    carUpdateInputState(var_s2, *((s32 *) (((char *) (((__repair_record_var_s2*)var_s2)->field_48)) + 0)), var_s0);
    ((__repair_record_var_s2*)var_s2)->field_14 |= 0x200;
    var_a1 = getCounterValue(var_s2);
    if (var_a1 < 0)
    {
      *((s8 *) (((char *) var_s0) + 5)) = 0;
      *((s8 *) (((char *) var_s0) + 4)) = 0;
      temp_v0_2 = (*((u8 *) (((char *) var_s0) + 1))) | 0x10;
      *((u8 *) (((char *) var_s0) + 1)) = temp_v0_2;
      temp_v1 = ((*((u8 *) (((char *) var_s0) + 2))) | (~temp_v0_2)) | 0x10;
      *((u8 *) (((char *) var_s0) + 2)) = temp_v1;
      *((s8 *) (((char *) var_s0) + 3)) = (s8) ((*((u8 *) (((char *) var_s0) + 1))) & temp_v1);
    }
    else
    {
      *((s8 *) (((char *) var_s0) + 4)) = 0;
      *((u8 *) (((char *) var_s0) + 5)) = 0x80;
    }
    if ((((u32) (var_a1 + 5)) < 0xBU) & (var_s5 == 0))
    {
      *((s8 *) (((char *) var_s0) + 5)) = 0;
      temp_v1_2 = (*((u8 *) (((char *) var_s0) + 1))) & 0xEF;
      *((u8 *) (((char *) var_s0) + 1)) = temp_v1_2;
      temp_v0_3 = ((*((u8 *) (((char *) var_s0) + 2))) | (~temp_v1_2)) | 0x10;
      *((u8 *) (((char *) var_s0) + 2)) = temp_v0_3;
      *((s8 *) (((char *) var_s0) + 3)) = (s8) ((*((u8 *) (((char *) var_s0) + 1))) & temp_v0_3);
      var_s0 = *(*((void ***) (gOrderState + 0x73F0)));
      var_s1 = *((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0xE));
      var_s3 = 0;
      if (var_s0 != NULL)
      {
        do
        {
          if ((*(*((s32 **) (((char *) var_s0) + 0x48)))) < 4)
          {
            var_a1 = getCounterValue(var_s0, var_a1);
            if (((!((*((s32 *) (((char *) var_s0) + 0x14))) & 0x100)) && (((u32) (var_a1 + 5)) < 0xBU)) && ((*((s32 *) (((char *) (*((void **) (((char *) var_s0) + 0x6C)))) + 0x10))) == 0))
            {
              var_s3 += 1;
              var_s1 -= 1;
            }
            if (((u16) (*((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0xE)))) >= 2U)
            {
              {
                s32 flags = (*((s32 *) (((char *) var_s0) + 0x14))) & 0x100;
                var_s1 -= flags != 0;
              }
            }
          }
          var_s0 = *((void **) (((char *) var_s0) + 4));
        }
        while (var_s0 != NULL);
      }
      if (var_s1 == 0)
      {
        temp_v1_3 = *((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0xE));
        if ((temp_v1_3 >= 2U) && ((var_s3 & 0xFFFF) != temp_v1_3))
        {
          race_reset();
          gRaceState = 0;
          input_clear_flags(0U, 0x1000);
          input_clear_flags(0U, 0x8000);
        }
        else
        {
          if (((u32) D_800AE44C) < 2U)
          {
            if ((*((s32 *) (((char *) (((__repair_record_var_s2*)var_s2)->field_48)) + 0))) < 4)
            {
              var_a0 = *(*((void ***) (gOrderState + 0x72FC)));
              if (var_a0 != NULL)
              {
                loop_23:
                if ((*((s32 *) (((char *) var_a0) + 0x24))) != var_s2)
                {
                  var_a0 = *((void **) (((char *) var_a0) + 4));
                  if (var_a0 != NULL)
                  {
                    goto loop_23;
                  }
                }

              }
              temp_v0_4 = list_find_node((void **)(var_a0 + 0x28), (u8 *)(&sDirectKey));
              {
                s32 two = 2;
                if (temp_v0_4 != NULL)
                {
                  temp_v1_4 = *((void **) (((char *) temp_v0_4) + 0x10));
                  if ((*((s32 *) (((char *) temp_v1_4) + 8))) != two)
                  {
                    *((s32 *) (((char *) temp_v1_4) + 8)) = two;
                  }
                }
              }
            }
            if (D_800AE44C == 0)
            {
              queueVoiceRecordWithLevel(0x10);
              if (!(gRaceFlags & 0x20))
              {
                gRaceFlags |= 0x20;
                voicesSetIdleParams(1);
                start_track_voices(stream_state + 0x10122);
                voicesSetIdleValue((s32) (gSpeedAccum * 80.0f));
              }
            }
          }
          new_var2 = ((char *) (*((void **) (stream_state + 0x32F2)))) + 0x1E;
          ((__repair_record_var_s2*)var_s2)->field_14 |= 0x80;
          temp_a0_2 = D_800AE44C + 1;
          D_800AE44C = temp_a0_2;
          if (temp_a0_2 == (((struct { u8 pad[0xE]; u16 e; } *) (*((void **) (stream_state + 0x32F2))))->e * 0x4B))
          {
            temp_v1_5 = *((u16 *) new_var2);
            gPadFlags &= ~1;
            if ((temp_v1_5 != 0) & (temp_v1_5 != 5))
            {
              if ((*((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0x36))) != 0)
              {
                var_a0_2 = var_s4 * 2;
                if ((*((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0xE))) == 1)
                {
                  {
                    s32 i = 0;
                    do
                    {
                      input_clear_flags(i & 0xFF, 1);
                      i++;
                    }
                    while (((u32) (i & 0xFFFF)) < ((u16) (*((u16 *) (((char *) (*((void **) (stream_state + 0x32F2)))) + 0xE)))));
                  }
                  gPadFlags |= 0x80;
                  temp_v0_5 = findObjectById((var_s4 * 2) + 2);
                  *((void **) (stream_state + 0x7CD6)) = temp_v0_5;
                  initObjectRectSet(temp_v0_5);
                }
                else
                {
                  goto block_39;
                }
              }
              else
              {
                var_a0_2 = var_s4 * 2;
                block_39:
                temp_v0_6 = findObjectById(var_a0_2 + 2);
                { extern void *gCamera; gCamera = temp_v0_6; }
                releaseNamedRectSet(temp_v0_6);
                race_set_running(var_s2);
                controllerUpdatePortSlots();
                gPadFlags |= 1;
                temp_v0_7 = findObjectById((((struct { u8 pad[0xE]; u16 e; } *) (*((void **) (stream_state + 0x32F2))))->e * 2) | 1);
                *((void **) (stream_state + 0x7CD6)) = temp_v0_7;
                ((struct { u8 pad[8]; s32 v; } *) (*((void **) (((char *) list_find_node((void **)(temp_v0_7 + 0x28), (u8 *)(&D_800A4DF4))) + 0x10))))->v = 1;
                temp_v0_8 = findObjectById((((struct { u8 pad[0xE]; u16 e; } *) gRecords)->e * 2) + 2);
                *((void **) (stream_state + 0x7CD6)) = temp_v0_8;
                view_gfx_setup(((struct { u8 pad[0x178]; s32 x; } *) temp_v0_8)->x);
                { extern void *gCamera; raceObjSetupOnce(gCamera); }
                var_s2 = *(*((void ***) (gOrderState + 0x73F0)));
                if (var_s2 != NULL)
                {
                  do
                  {
                    *((s32 *) (((char *) (((__repair_record_var_s2*)var_s2)->field_48)) + 0x20)) = 8;
                    ((__repair_record_var_s2*)var_s2)->field_14 |= 0x10;
                    var_s2 = ((__repair_record_var_s2*)var_s2)->field_4;
                  }
                  while (var_s2 != NULL);
                }
                gRaceState = 2;
                gPadFlags |= 0xA00;
              }
            }
            else
            {
              race_set_running(var_s2, *((void **) (stream_state + 0x32F2)));
            }
          }
        }
      }
    }
  }
  else
  {
    temp_v0_9 = findObjectById((var_s4 * 2) + 2);
    *((void **) (stream_state + 0x7CD6)) = temp_v0_9;
    releaseNamedRectSet(temp_v0_9);
    race_set_running(var_s2);
    gRaceState = 5;
    D_800C8120 = 0;
  }
  if (var_s5 != 0)
  {
    D_800AE44C = 0U;
    ((__repair_record_var_s2*)var_s2)->field_14 &= ~0x200;
    if (gRaceState != 1)
    {
      *((s32 *) (((char *) (((__repair_record_var_s2*)var_s2)->field_48)) + 0x20)) = (s32) (MapTypeCode(*((u16 *) (((char *) (((__repair_record_var_s2*)var_s2)->field_48)) + 2))) & 0xFFFF);
    }
  }
  if (gSelectStepConfirmed != 0)
  {
    temp_v0_10 = findObjectById((var_s4 * 2) + 2);
    *((void **) (stream_state + 0x7CD6)) = temp_v0_10;
    new_var = 0x73F0;
    releaseNamedRectSet(temp_v0_10);
    activateStreamEntry();
    obj_list_run_stages(*((void ***) (gOrderState + new_var)));
    nodeListForEach(*((void ***) (gOrderState + new_var)), &setNodeFlags, 0x10);
    list_for_each(*((void ***) (gOrderState + 0x72FC)), &objResetStreamNodes);
    gSelectStepConfirmed = 0;
  }
}
