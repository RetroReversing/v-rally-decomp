#include "common.h"

#define F(e,t,o) (*(t*)((u8*)(e)+(o)))
s32 taskOpen(s32, s32, s32);
s32 taskRecvMsg(s32);
s32 orderWaitMessage(s32, s32);
void motor_pak_init_all(void);
void osSetControllerMotor(s32);
void motor_pak_reset(s32, u8);
s32 osContStartQuery(void *);
s32 osContGetQuery(void *);
s32 osContStartReadData(void *);
s32 osContGetReadData(void *);
extern void *gControllerInputContext;
extern s32 gOrderState;

/* Controller polling loop, runs forever. Each pass waits for the pad-poll flag, reads the
 * controllers, and updates each pad's button state and its node timers. Every 30 passes
 * it calls motor_pak_init_all once. */
void padPollLoop(void)
{
  void *contPkt;
  s32 hitCount;
  s32 taskHandle;
  s32 prevState;
  s32 padIdx;
  s32 pollCount;
  void *ctlBase;
  s32 motorStateOn;
  s32 curState;
  u16 rawButtons;
  u16 latchMask;
  void *inputCtx;
  void *padSlot;
  void *motor;
  void *padState;
  void *motor2;
  pollCount = 0;
  padIdx = taskOpen(4, 0, 8);
  taskHandle = padIdx;
  contPkt = (u8 *) (&gOrderState);
  contPkt = contPkt + 0x5A38;
  motorStateOn = 2;
  *((u8 *) (((u8 *) gControllerInputContext) + 0x39C)) = (u8) ((*((u8 *) (((u8 *) gControllerInputContext) + 0x39C))) | 1);
  loop:
  taskRecvMsg(taskHandle);

  if (!((*((u8 *) (((u8 *) gControllerInputContext) + 0x39C))) & 1))
  {
    goto loop;
  }
  osContStartReadData(contPkt);
  orderWaitMessage(0, 3);
  osContGetReadData(((u8 *) gControllerInputContext) + 0x1C);
  osContStartQuery(contPkt);
  orderWaitMessage(0, 3);
  osContGetQuery(((u8 *) gControllerInputContext) + 0xC);
  inputCtx = gControllerInputContext;
  for (padIdx = 0; padIdx < (*((s32 *) (((u8 *) inputCtx) + 4))); padIdx++)
  {
    #ifdef PORT
    padSlot = (void *) ((padIdx * 4) + ((u8 *) inputCtx));
#else
    padSlot = (void *) ((padIdx * 4) + ((s32) inputCtx));
#endif
    rawButtons = *(*((u16 **) (((u8 *) padSlot) + 0x34)));
    padState = (void *) (((*((u8 *) (((u8 *) (*((void **) (((u8 *) padSlot) + 0x38C)))) + 3))) * 2) +
#ifdef PORT
    ((u8 *) inputCtx));
#else
    ((s32) inputCtx));
#endif
    *((u16 *) (((u8 *) padState) + 0x44)) = rawButtons;
    latchMask = (*((u16 *) (((u8 *) padState) + 0x4C))) | (~rawButtons);
    *((u16 *) (((u8 *) padState) + 0x4C)) = latchMask;
    *((s16 *) (((u8 *) padState) + 0x54)) = (s16) ((*((u16 *) (((u8 *) padState) + 0x44))) & latchMask);
    motor = *((void **) (((u8 *) padSlot) + 0x38C));
    curState = *((s32 *) (((u8 *) motor) + 4));
    if (curState == 1)
    {
      prevState = *((s32 *) (((u8 *) motor) + 8));
      if (prevState == curState)
      {
        hitCount = *((s32 *) (((u8 *) motor) + 0x10));
        *((s32 *) (((u8 *) motor) + 0x10)) = hitCount + 1;
        if ((*((s32 *) (((u8 *) motor) + 0xC))) == hitCount)
        {
          osSetControllerMotor(*((s32 *) (((u8 *) (*((void **) (((u8 *) padSlot) + 0x38C)))) + 0)));
          *((s32 *) (((u8 *) (*((void **) (((u8 *) (((u8 *) gControllerInputContext) + (padIdx * 4))) + 0x38C)))) + 0x10)) = prevState;
        }
        else
        {
          motor2 = *((void **) (((u8 *) padSlot) + 0x38C));
          if ((*((s32 *) (((u8 *) motor2) + 0x10))) == motorStateOn)
          {
            motor_pak_reset(*((s32 *) (((u8 *) motor2) + 0)), *((u8 *) (((u8 *) motor2) + 0x14)));
          }
        }
      }
      else
        if ((*((volatile s32 *) (((u8 *) motor) + 8))) == 0)
      {
        motor_pak_reset(*((s32 *) (((u8 *) motor) + 0)), *((u8 *) (((u8 *) motor) + 0x14)));
        *((s32 *) (((u8 *) (*((void **) (((u8 *) (((u8 *) gControllerInputContext) + (padIdx * 4))) + 0x38C)))) + 8)) = motorStateOn;
      }
    }
    inputCtx = gControllerInputContext;
  }

  pollCount++;
  if ((pollCount & 0xFF) != 0x1E)
  {
    goto loop;
  }
  pollCount = 0;
  motor_pak_init_all();
  goto loop;
}
