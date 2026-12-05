#include "common.h"

extern unsigned char gSelectDrawCount;void *textObjGet(u32);
s32 group_set_color();
void draw_palette_sprite(void *, s16, s16, void *);
s32 format_to_buffer();
extern char sDrawCountFormat[];
extern char gOrderState[];

/* Formats gSelectDrawCount into a 4-character label and draws it with the text object
 * 5 colour and position. */
/* Formats gSelectDrawCount into a four-character label ("%d%%") and draws it with the text object 5's colour and position. */ void selectDrawCountLabel(void)
{
    s8 label[5];
    void *textObj;

    textObj = textObjGet(5);
    group_set_color(textObj, *((u8 *) (((char *) textObj) + 0xB)), *((u8 *) (((char *) textObj) + 0xC)), *((u8 *) (((char *) textObj) + 0xD)), (s32) (*((u8 *) (((char *) textObj) + 0xE))));
    label[4] = 0;
    format_to_buffer(label, &sDrawCountFormat, gSelectDrawCount);
    draw_palette_sprite((void *)(textObj), (s16)(*((s16 *) (((char *) textObj) + 6))), (s16)(*((s16 *) (((char *) textObj) + 8))), (void *)(label));
}
