#include "common_local_source_599.h"

/* Clips the object's bounding box against the viewer's frustum planes, builds the face matrices for the faces that pass, and appends the visible ones to the viewer and object face lists. Returns the packed visible count. */ u8 clipObjectFaces(void *object, void *viewer)
{
  Scratch frame; Vec3 *vp;
  char *faceBase;
  char *other;
  int oldCount;
  int otherCount;
  char *new_var3;
  char *new_var;
  u16 new_var2;
  int k; unsigned more;
  int count;
  int faceIndex;
  unsigned int i;
  unsigned int vertex;
  unsigned int j;u32 x0,x1,x2,x3;
  char *a;
  char *b;
  char *rot;char *raw;
#ifdef PORT
  char *fp;
#endif


  s8 *table,*table0,*table1,*table2;
  raw = (*(char *volatile *)((char *)viewer+0x5c));
  a = (*(char *volatile *)((char *)viewer+0x8c));
  b = P(object, 0x8c);
  faceBase = a + 0x104;
  other = b + 0x338;
  oldCount = W(a, 0x100);
  otherCount = W(b, 0x334);
  rot=raw+0x40;
  mat3_copy_transposed(rot, &frame.mat);
  frame.bounds[2] = W(P(viewer, 0x80), 0xec) + 15;
  frame.bounds[3] = W(P(viewer, 0x80), 0xf0) + 15;
  frame.bounds[5] = W(P(viewer, 0x80), 0xf4) + 15;
  frame.bounds[0] = W(P(viewer, 0x80), 0x88) - 15;
  frame.bounds[1] = W(P(viewer, 0x80), 0x8c) - 15;
  frame.bounds[4] = W(P(viewer, 0x80), 0x90) - 50;
  {
    s8 one=1;
    s8 *p = frame.flags;
    do
    {
      *(p++) = one;
    }
    while (p < (frame.flags + 6));
  }
  frame.delta[0] = W(P(object, 0x5c), 0x54) - W(rot, 0x14);
  frame.delta[1] = W(P(object, 0x5c), 0x58) - W(rot, 0x18);
  frame.delta[2] = W(P(object, 0x5c), 0x5c) - W(rot, 0x1c);
  transformVecByMat3(&frame.mat, frame.delta, &frame.out);
  if (frame.out.x > 0)
  {
    frame.flags[1] = 0;
  }
  else
    if (frame.out.x == 0)
  {
    frame.flags[3] = (frame.flags[1] = 0);
  }
  else
    if (frame.out.x < 0)
  {
    frame.flags[3] = 0;
  }
  if (frame.out.y > 0)
  {
    frame.flags[4] = 0;
  }
  else
    if (frame.out.y == 0)
  {
    frame.flags[4] = 0;
    frame.flags[5] = 0;
  }
  else
    if (frame.out.y < 0)
  {
    frame.flags[5] = 0;
  }
  if (frame.out.z > 0)
  {
    frame.flags[0] = 0;
  }
  else
    if (frame.out.z == 0)
  {
    frame.flags[0] = 0;
    frame.flags[2] = 0;
  }
  else
    if (frame.out.z < 0)
  {
    frame.flags[2] = 0;
  }
  frame.zero.p.x = 0;
  frame.zero.p.z = 0;
  frame.dir.p.x = frame.out.x;
  frame.dir.p.z = frame.out.z;
i=0;
{ int *test0=&frame.test;
  for (table0 = D_8009E270; i < 4; i++, table0 += 2)
  {
    if (frame.flags[i])
    {
      frame.pair.p.x = W(P(viewer, 0x80), (table0[0] * 20) + 0x60);
      frame.pair.p.z = W(P(viewer, 0x80), (table0[0] * 20) + 0x68);
      crossSumPacked(frame.pair.word, frame.zero.word, frame.dir.word, test0);
      x0=i*2;
      if (frame.test > 0)
      {
        frame.pair.p.x = W(P(viewer, 0x80), (D_8009E271[x0] * 20) + 0x60);
        frame.pair.p.z = W(P(viewer, 0x80), (D_8009E271[x0] * 20) + 0x68);
        crossSumPacked(frame.pair.word, frame.zero.word, frame.dir.word, test0);
        if (frame.test < 0)
        {
          break;
        }
        frame.flags[i] = 0;
      }
    }
  }
}


  for (x0 = i + 1; x0 < 4; x0++)
  {
    frame.flags[x0] = 0;
  }

  if ((i == 2) || (i == 0))
  {
    x1 = i;
    frame.dir.p.x = frame.out.y;
    frame.dir.p.z = frame.out.z;
    if (x1 < 6)
    {
int *test1=&frame.test;
    table1 = D_8009E278 + i * 2;
    for (; x1 < 6; x1++, table1 += 2)
    {
      if (frame.flags[x1])
      {
        frame.pair.p.x = W(P(viewer, 0x80), (table1[0] * 20) + 0x64);
        frame.pair.p.z = W(P(viewer, 0x80), (table1[0] * 20) + 0x68);
        crossSumPacked(frame.pair.word, frame.zero.word, frame.dir.word, test1);
        i=x1*2;
        if (frame.test > 0)
        {
          frame.pair.p.x = W(P(viewer, 0x80), (D_8009E279[i] * 20) + 0x64);
          frame.pair.p.z = W(P(viewer, 0x80), (D_8009E279[i] * 20) + 0x68);
          crossSumPacked(frame.pair.word, frame.zero.word, frame.dir.word, test1);
          if (frame.test < 0)
          {
            break;
          }
          frame.flags[x1] = 0;
        }
      }
    }
    }

  }
  else
  {
    x1 = i;
    frame.dir.p.x = frame.out.x;
    frame.dir.p.z = frame.out.y;
    if (x1 < 6)
    {
int *test2=&frame.test;
    table2 = D_8009E284 + i * 2;
    for (; x1 < 6; x1++, table2 += 2)
    {
      if (frame.flags[x1])
      {
        frame.pair.p.x = W(P(viewer, 0x80), (table2[0] * 20) + 0x60);
        frame.pair.p.z = W(P(viewer, 0x80), (table2[0] * 20) + 0x64);
        crossSumPacked(frame.pair.word, frame.zero.word, frame.dir.word, test2);
        i=x1*2;
        if (frame.test < 0)
        {
          frame.pair.p.x = W(P(viewer, 0x80), (D_8009E285[i] * 20) + 0x60);
          frame.pair.p.z = W(P(viewer, 0x80), (D_8009E285[i] * 20) + 0x64);
          crossSumPacked(frame.pair.word, frame.zero.word, frame.dir.word, test2);
          if (frame.test > 0)
          {
            break;
          }
          frame.flags[x1] = 0;
        }
      }
    }
    }

  }
faceIndex=x1;count=0;i=0;vp=&frame.v;if(vp){x0=oldCount+(((u32)(u8)faceIndex)>>8);}else{x0=oldCount;}x2=(x0<<3)-x0;x2<<=3;
#ifdef PORT
fp = faceBase + x2;
#else
x0=x2+(u32)faceBase;
#endif
for (;(more=i<12);i++)
  {
    frame.v = *((Vec3 *)(P(object, 0x80) + 0x1f0 + i*20));
    frame.v.x -= W(rot, 0x14);
    frame.v.y -= W(rot, 0x18);
    frame.v.z -= W(rot, 0x1c);
    vec3Square(vp, &frame.out);
    frame.out.x += frame.out.y + frame.out.z;
    if (frame.out.x > 0x270ff)
    {
      continue;
    }
    frame.delta[0] = frame.v.x;
    frame.delta[1] = frame.v.y;
    frame.delta[2] = frame.v.z;
    transformVecByMat3(&frame.mat, frame.delta, vp);
    if (!((((((frame.v.x < frame.bounds[2]) && (frame.bounds[0] < frame.v.x)) && (frame.v.y < frame.bounds[3])) && (frame.bounds[1] < frame.v.y)) && (frame.v.z < frame.bounds[5])) && (frame.bounds[4] < frame.v.z)))
    {
      continue;
    }
    switch (faceIndex)
    {
      case 0:
        frame.out.x = frame.bounds[4] - frame.v.z;
        frame.face.m[0] = H(rot, 0);
        frame.face.m[3] = H(rot, 6);
        frame.face.m[6] = H(rot, 12);
        frame.face.m[1] = -H(rot, 4);
        frame.face.m[4] = -H(rot, 10);
        frame.face.m[7] = -H(rot, 16);
        frame.face.m[2] = H(rot, 2);
        frame.face.m[5] = H(rot, 8);
        frame.face.m[8] = H(rot, 14);
        break;

      case 2:
        frame.out.x = frame.v.z - frame.bounds[5];
        frame.face.m[0] = -H(rot, 0);
        frame.face.m[3] = -H(rot, 6);
        frame.face.m[6] = -H(rot, 12);
        frame.face.m[1] = H(rot, 4);
        frame.face.m[4] = H(rot, 10);
        frame.face.m[7] = H(rot, 16);
        frame.face.m[2] = H(rot, 2);
        frame.face.m[5] = H(rot, 8);
        frame.face.m[8] = H(rot, 14);
        break;

      case 1:
        frame.out.x = frame.bounds[0] - frame.v.x;
        frame.face.m[0] = -H(rot, 4);
        frame.face.m[3] = -H(rot, 10);
        frame.face.m[6] = -H(rot, 16);
        frame.face.m[1] = -H(rot, 0);
        frame.face.m[4] = -H(rot, 6);
        frame.face.m[7] = -H(rot, 12);
        frame.face.m[2] = H(rot, 2);
        frame.face.m[5] = H(rot, 8);
        frame.face.m[8] = H(rot, 14);
        break;

      case 3:
        frame.out.x = frame.v.x - frame.bounds[2];
        frame.face.m[0] = H(rot, 4);
        frame.face.m[3] = H(rot, 10);
        frame.face.m[6] = H(rot, 16);
        frame.face.m[1] = H(rot, 0);
        frame.face.m[4] = H(rot, 6);
        frame.face.m[7] = H(rot, 12);
        frame.face.m[2] = H(rot, 2);
        frame.face.m[5] = H(rot, 8);
        frame.face.m[8] = H(rot, 14);
        break;

      case 4:
        frame.out.x = frame.bounds[1] - frame.v.y;
        new_var = rot;
        frame.face.m[0] = H(new_var, 4);
        frame.face.m[3] = H(rot, 10);
        frame.face.m[6] = H(rot, 16);
        frame.face.m[1] = -H(rot, 2);
        frame.face.m[4] = -H(rot, 8);
        frame.face.m[7] = -H(rot, 14);
        frame.face.m[2] = H(rot, 0);
        frame.face.m[5] = H(rot, 6);
        frame.face.m[8] = H(rot, 12);
        break;

      case 5:
        frame.out.x = frame.v.y - frame.bounds[3];
        frame.face.m[0] = -H(rot, 4);
        frame.face.m[3] = -H(rot, 10);
        frame.face.m[6] = -H(rot, 16);
        frame.face.m[1] = H(new_var3 = rot, 2);
        frame.face.m[4] = H(rot, 8);
        frame.face.m[7] = H(rot, 14);
        frame.face.m[2] = H(rot, 0);
        frame.face.m[5] = H(rot, 6);
        frame.face.m[8] = H(rot, 12);
        break;

    }

    if (frame.out.x > 0)
    {
      frame.out.x = 0;
    }
    else
      if (i >= 4)
    {
      #ifdef PORT
char *p = other + (u32)otherCount*48;
#else
u32 p = (u32)otherCount*48+(u32)other;
#endif
      W(p, 0x28) = frame.out.x << 4;
      W(p, 0x24) = i;
      P(p, 0x20) = viewer;
      *((Matrix32 *) p) = frame.face;
      W(p, 0x2c) = 1;
      W(P(object, 0x8c), 0x334) = otherCount + 1;
    }
    if (i < 4)
    {
      W(P(object, 0x80), 0x310 + (i * 4)) = frame.out.x;
      W(P(object, 0x80), 0x320 + (i * 4)) = 1;
      {Matrix32 *base=(Matrix32 *)(P(object,0x8c)+0x30); base[i]=frame.face;}
    }
    if (frame.out.x < 0)
    {
      count++;
      #ifdef PORT
W(fp, 0x30) = frame.out.x << 4;
#else
W(((char *)x0), 0x30) = frame.out.x << 4;
#endif
      #ifdef PORT
W(fp, 0x34) = 1;
#else
W(((char *)x0), 0x34) = 1;
#endif
      #ifdef PORT
W(fp, 0x2c) = i;
#else
W(((char *)x0), 0x2c) = i;
#endif
      #ifdef PORT
P(fp, 0x28) = object;
#else
P(((char *)x0), 0x28) = object;
#endif
      #ifdef PORT
if (faceIndex == 0) H(fp, 0) = 0; else H(fp, 0) = frame.v.x;
#else
if (faceIndex == 0) H(((char *)x0), 0) = 0; else H(((char *)x0), 0) = frame.v.x;
#endif
      #ifdef PORT
H(fp, 2) = frame.v.y;
#else
H(((char *)x0), 2) = frame.v.y;
#endif
      #ifdef PORT
H(fp, 4) = frame.v.z;
#else
H(((char *)x0), 4) = frame.v.z;
#endif
      frame.face.m[1] = -frame.face.m[1];
      frame.face.m[4] = -frame.face.m[4];
      frame.face.m[7] = -frame.face.m[7];
      new_var2 = frame.face.m[2];
      frame.face.m[2] = -new_var2;
      frame.face.m[5] = -frame.face.m[5];
      frame.face.m[8] = -frame.face.m[8];
      #ifdef PORT
*((Matrix32 *) (fp + 8)) = frame.face;
#else
*((Matrix32 *) (((char *)x0) + 8)) = frame.face;
#endif
      if (oldCount < 10)
      {
        W(P(viewer, 0x8c), 0x100) = oldCount + 1;
      }
    }
  }

  { u8 finalCount=(u8)count; if(finalCount) return more | ((finalCount<<8)>>16); else return more; }
}
