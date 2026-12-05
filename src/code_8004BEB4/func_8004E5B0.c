#include "common.h"

#define U(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define H(p,o) (*(s16*)((char*)(p)+(o)))
typedef struct 
{
  u16 v0;
  u16 v1;
  u16 v2;
  u16 v3;
} BS;
extern int gSnapIndex;
u8 gridCenterColumnWinner(void *, int);
void stepStreamSlotState(void *);
/* Chooses the four-halfword node state for an object from its type code, flags and the current snap index, then nudges v0 by comparing neighbouring speeds. */ /* Chooses the four-halfword state in 'out' for an object from its type code (offset 0x8c), flags (offset 10) and the current snap index, then nudges v0 up or down by comparing the neighbouring speeds. */ int pathNodeState(char *object, BS *nodeState)
{
  u8 speedAdjusted = 0;
  int highLimit = 800;
  int lowLimit = 200;
  u8 isSpecial;
  int flags;
  nodeState->v1 = 0;
  isSpecial = 0;
  if (((U(object, 0x8c) != 15) & (U(object, 0x8c) != 22)) && (U(object, 0x8c) != 28))
  {
    flags = U(object, 10);
    if (flags & 8)
    {
      isSpecial = 1;
      nodeState->v1 = 1;
      nodeState->v0 = 2;
    }
    else
      if (flags & 4)
    {
      isSpecial = 1;
      nodeState->v0 = (nodeState->v1 = 2);
    }
    else
      if (flags & 16)
    {
 do { isSpecial = 1; } while (0);
      nodeState->v0 = (nodeState->v1 = 6);
    }
    else
      if (flags & 64)
    {
      nodeState->v0 = (nodeState->v1 = 6);
    }
    else
      if (flags & 32)
    {
      isSpecial = 1;
      nodeState->v0 = 6;
      nodeState->v1 = 9;
    }
  }
  if (!nodeState->v1)
  {
    switch (U(object, 0x8c))
    {
      case 9:
        nodeState->v1 = 1;
        nodeState->v0 = 1;
        nodeState->v3 = 0;
        break;

      case 10:
        nodeState->v1 = 1;
        nodeState->v0 = 0;
        nodeState->v3 = 1;
        if (((gSnapIndex == 2) || (gSnapIndex == 7)) || (gSnapIndex == 5))
      {
        nodeState->v0 = 1;
      }
        break;

      case 11:
        nodeState->v1 = 1;
        nodeState->v0 = 1;
        nodeState->v3 = 1;
        if (gSnapIndex == 1)
      {
        lowLimit = 460;
      }
        break;

      case 12:
        nodeState->v1 = 1;
        nodeState->v0 = 1;
        nodeState->v3 = 1;
        break;

      case 13:
        nodeState->v1 = 1;
        nodeState->v0 = 1;
        nodeState->v3 = 0;
        if (gSnapIndex == 0)
      {
        lowLimit = 280;
      }
        break;

      case 14:
        nodeState->v1 = 1;
        nodeState->v0 = 1;
        nodeState->v3 = 1;
        break;

      case 15:
        nodeState->v1 = 1;
        nodeState->v0 = 2;
        nodeState->v3 = 0;
        break;

      case 16:
        nodeState->v1 = 1;
        nodeState->v0 = 1;
        nodeState->v3 = 0;
        break;

      case 18:
        nodeState->v1 = 2;
        nodeState->v0 = 1;
        if ((gSnapIndex == 5) || (gSnapIndex == 1))
      {
        nodeState->v0 = 0;
      }
        if (gSnapIndex == 6)
      {
        lowLimit = 140;
      }
        nodeState->v3 = 1;
        break;

      case 19:
        nodeState->v1 = 1;
        nodeState->v0 = 0;
        if (gSnapIndex == 5)
      {
        highLimit = 650;
      }
        if (gSnapIndex == 0)
      {
        highLimit = 600;
      }
        if (gSnapIndex == 6)
      {
        highLimit = 650;
      }
        nodeState->v3 = 1;
        break;

      case 20:
        nodeState->v1 = 1;
        nodeState->v0 = 0;
        nodeState->v3 = 2;
        if (gSnapIndex == 5)
      {
        nodeState->v1 = 0;
        nodeState->v0 = 0;
        nodeState->v3 = 0;
      }
        if (((gSnapIndex == 6) || (gSnapIndex == 4)) || (gSnapIndex == 7))
      {
        nodeState->v1 = 4;
        nodeState->v0 = 4;
        nodeState->v3 = 2;
      }
        break;

      case 21:
        nodeState->v1 = 1;
        nodeState->v0 = 1;
        nodeState->v3 = 1;
        break;

      case 22:
        nodeState->v1 = 1;
        nodeState->v0 = 2;
        nodeState->v3 = 2;
        break;

      case 23:
        nodeState->v1 = 2;
        nodeState->v0 = 0;
        nodeState->v3 = 0;
        if (gSnapIndex == 1)
      {
        nodeState->v0 = 1;
      }
        if (gSnapIndex == 6)
      {
        highLimit = 1100;
      }
        if (gSnapIndex == 7)
      {
        nodeState->v0 = 1;
        lowLimit = 190;
      }
        break;

      case 24:
        nodeState->v1 = 1;
        nodeState->v0 = 0;
        nodeState->v3 = 0;
        if (gSnapIndex == 6)
      {
        highLimit = 1100;
      }
        if (gSnapIndex == 1)
      {
        highLimit = 1230;
      }
        if (gSnapIndex == 7)
      {
        nodeState->v0 = 1;
      }
        if (gSnapIndex == 5)
      {
        highLimit = 609;
      }
        break;

      case 25:
        nodeState->v1 = 1;
        nodeState->v0 = 0;
        nodeState->v3 = 2;
        break;

      case 28:
        nodeState->v1 = 4;
        nodeState->v0 = 4;
        nodeState->v3 = 2;
        break;

      case 29:
        nodeState->v1 = 1;
        nodeState->v0 = 0;
        nodeState->v3 = 0;
        break;

      case 30:
        nodeState->v1 = 1;
        nodeState->v0 = 0;
        nodeState->v3 = 0;
        break;

      default:
        if (!nodeState->v1)
      {
        nodeState->v1 = 0;
        nodeState->v0 = 0;
        nodeState->v3 = 0;
      }
        break;

    }

  }
  if (B(object, 0x92) == 77)
  {
    nodeState->v1 = 6;
    nodeState->v0 = 6;
    nodeState->v3 = 1;
    if (gridCenterColumnWinner(object, 0) == 2)
    {
      nodeState->v1 = 3;
      nodeState->v0 = 3;
    }
    isSpecial = gridCenterColumnWinner(object, 9);
    if (isSpecial == 2)
    {
      nodeState->v1 = 8;
      nodeState->v0 = 6;
    }
    if ((gSnapIndex == 1) && (U(object, 0x8c) == 1))
    {
      nodeState->v1 = 0;
      nodeState->v0 = 0;
      nodeState->v3 = 0;
    }
    if ((gSnapIndex == 5) && ((U(object, 0x8c) == 17) || (U(object, 0x8c) == 1)))
    {
      nodeState->v1 = 0;
      nodeState->v0 = 0;
      nodeState->v3 = 0;
    }
    if ((gSnapIndex == 6) && (U(object, 0x8c) == 20))
    {
      nodeState->v1 = 0;
      nodeState->v0 = 0;
      nodeState->v3 = 0;
    }
  }
  if ((nodeState->v1 != 0) & (!isSpecial))
  {
    if (U(object, 10) & 0x100)
    {
      stepStreamSlotState(nodeState);
    }
    if (nodeState->v0 == 0)
    {
      if (nodeState->v3 == 0)
      {
        if ((H(P(object, 0x78), 0) > highLimit) && (nodeState->v1 == 2))
        {
          nodeState->v0++;
          speedAdjusted = 1;
        }
        else
          if ((H(P(object, 0x78), 2) > highLimit) && (nodeState->v1 == 1))
        {
          nodeState->v0++;
          speedAdjusted = 1;
        }
      }
      else
        if ((nodeState->v3 == 1) && P(object, 0x58))
      {
        if ((H(P(P(object, 0x58), 0x78), 0) > highLimit) && (nodeState->v1 == 2))
        {
          nodeState->v0++;
          speedAdjusted = 1;
        }
        else
          if ((H(P(P(object, 0x58), 0x78), 2) > highLimit) && (nodeState->v1 == 1))
        {
          nodeState->v0++;
          speedAdjusted = 1;
        }
      }
    }
    if ((nodeState->v0 == 1) & (!speedAdjusted))
    {
      if (nodeState->v3 == 0)
      {
        if ((H(P(object, 0x78), 2) > lowLimit) && (nodeState->v1 == 2))
        {
          nodeState->v0--;
        }
        else
          if ((H(P(object, 0x78), 0) > lowLimit) && (nodeState->v1 == 1))
        {
          nodeState->v0--;
        }
      }
      else
        if ((nodeState->v3 == 1) && P(object, 0x58))
      {
        if ((H(P(P(object, 0x58), 0x78), 2) > lowLimit) && (nodeState->v1 == 2))
        {
          nodeState->v0--;
        }
        else
          if ((H(P(P(object, 0x58), 0x78), 0) > lowLimit) && (nodeState->v1 == 1))
        {
          nodeState->v0--;
        }
      }
    }
  }
  return isSpecial;
}
