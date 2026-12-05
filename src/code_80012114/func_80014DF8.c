#include "common.h"

extern s32 gSceneSlot0;
extern void *obj_get_owner(s32);

#define SCREEN_W 0x140
#define SCREEN_H 0xF0
#define SCREEN_STRIDE 0x280

/* Draws a circle outline of radius radius around (cx, cy) into the 320x240 16-bit
 * framebuffer, using the midpoint algorithm with 8-way symmetry. Pixels off
 * screen are skipped; the fast path is used when the circle is fully on screen. */
#ifdef PORT
void drawCircleOutline(s32 cx, s32 cy, s32 radius, s32 color) {
    s16 *fb = (s16 *)obj_get_owner(gSceneSlot0);
    s32 err;
    u32 dx;
    u32 rsq;
#define PORT_PLOT(X, Y) do { if (((u32)(X) < 0x140U) & ((u32)(Y) < 0xF0U)) fb[(Y) * 0x140 + (X)] = color; } while (0)
    rsq = radius * radius;
    err = rsq - radius;
    dx = 0;
    do {
        PORT_PLOT(cx + dx, cy - radius);
        PORT_PLOT(cx - dx, cy - radius);
        PORT_PLOT(cx + dx, cy + radius);
        PORT_PLOT(cx - dx, cy + radius);
        PORT_PLOT(cx + radius, cy - dx);
        PORT_PLOT(cx - radius, cy - dx);
        PORT_PLOT(cx + radius, cy + dx);
        PORT_PLOT(cx - radius, cy + dx);
        dx++;
        rsq += 1 - dx * 2;
        if (err >= rsq) {
            radius--;
            err -= radius * 2;
        }
    } while (radius >= dx);
#undef PORT_PLOT
}
#else
void drawCircleOutline(s32 cx, s32 cy, s32 radius, s32 color) {
    s32 pad[2]; s32 *fb;
    s32 err;
    u32 dx;
    u32 rsq;
    s32 clipped;
    s32 px;
    s32 py;

    fb = (s32 *)obj_get_owner(gSceneSlot0);
    rsq = radius * radius;
    err = rsq - radius;
    dx = 0;
    clipped = ((u32)(cx + radius) >= 0x140U || (u32)(cy + radius) >= 0xF0U);
    do {
        if (clipped) {
            px = cx + dx;
            py = cy - radius;
            if (((u32)px < 0x140U) & ((u32)py < 0xF0U)) {
                *(s16 *)(py * 0x280 + (px * 2 + (s32)fb)) = color;
            }
            px = cx - dx;
            if (((u32)px < 0x140U) & ((u32)py < 0xF0U)) {
                *(s16 *)(py * 0x280 + (px * 2 + (s32)fb)) = color;
            }
            px = cx + dx;
            py = cy + radius;
            if (((u32)px < 0x140U) & ((u32)py < 0xF0U)) {
                *(s16 *)(py * 0x280 + (px * 2 + (s32)fb)) = color;
            }
            px = cx - dx;
            if (((u32)px < 0x140U) & ((u32)py < 0xF0U)) {
                *(s16 *)(py * 0x280 + (px * 2 + (s32)fb)) = color;
            }
            px = cx + radius;
            py = cy - dx;
            if (((u32)px < 0x140U) & ((u32)py < 0xF0U)) {
                *(s16 *)(py * 0x280 + (px * 2 + (s32)fb)) = color;
            }
            px = cx - radius;
            if (((u32)px < 0x140U) & ((u32)py < 0xF0U)) {
                *(s16 *)(py * 0x280 + (px * 2 + (s32)fb)) = color;
            }
            px = cx + radius;
            py = cy + dx;
            if (((u32)px < 0x140U) & ((u32)py < 0xF0U)) {
                *(s16 *)(py * 0x280 + (px * 2 + (s32)fb)) = color;
            }
            px = cx - radius;
            if (((u32)px < 0x140U) & ((u32)py < 0xF0U)) {
                *(s16 *)(py * 0x280 + (px * 2 + (s32)fb)) = color;
            }
        } else {
            *(s16 *)(((cx+dx)*2+(s32)fb) + (cy-radius)*0x280) = color;
            *(s16 *)((cy - radius) * 0x280 + ((cx - dx) * 2 + (s32)fb)) = color;
            *(s16 *)((cy + radius) * 0x280 + ((cx + dx) * 2 + (s32)fb)) = color;
            *(s16 *)((cy + radius) * 0x280 + ((cx - dx) * 2 + (s32)fb)) = color;
            *(s16 *)(((cx+radius)*2+(s32)fb) + (cy-dx)*0x280) = color;
            *(s16 *)((cy - dx) * 0x280 + ((cx - radius) * 2 + (s32)fb)) = color;
            *(s16 *)((cy + dx) * 0x280 + ((cx + radius) * 2 + (s32)fb)) = color;
            *(s16 *)((cy + dx) * 0x280 + ((cx - radius) * 2 + (s32)fb)) = color;
        }
        dx++;
        rsq += 1 - dx * 2;
        if (err >= rsq) {
            radius--;
            err -= radius * 2;
        }
    } while (radius >= dx);
}
#endif
