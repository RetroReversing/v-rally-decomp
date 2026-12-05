#include "common.h"

/* Copies two volume file-name templates into a local frame, clears the padding, resolves the texture
 * pack directory, then stamps the digits 1..8 into each template in turn and adds it as a texture pack. */
typedef struct {
    u8 b[13];
} Buf13;

typedef struct {
    u8 b[14];
} Buf14;

typedef struct {
    Buf13 a;
    u8 c[3];
    Buf14 d;
    u8 e[2];
} Frame;

extern Buf13 D_800A54B4;
extern Buf14 D_800A54C4;
extern char aTexPackDir[];
void memset(void *, s32, s32);
void streamAddTexturePack(void *);
void resolvePath(void *);

void hudLoadVolumePacks(void) {
    Frame nameFrame;
    s32 digit;

    nameFrame.a = D_800A54B4;
    memset(nameFrame.c, 0, 3);
    nameFrame.d = D_800A54C4;
    memset(nameFrame.e, 0, 2);
    resolvePath(aTexPackDir);
    digit = 1;
    do {
        nameFrame.a.b[7] = digit + 0x30;
        streamAddTexturePack(&nameFrame.a);
        digit++;
    } while ((u8)digit < 9);
    digit = 1;
    do {
        nameFrame.d.b[8] = digit + 0x30;
        streamAddTexturePack(&nameFrame.d);
        digit++;
    } while ((u8)digit < 9);
}
