#include "common.h"

extern s32 gWeatherParam;
extern s32 gShadeMode;
extern char gTextTagStart[], gTextTagDay[], gTextTagDusk[], gTextTagNight[], gTextTagRain[], gTextTagSnow[], gTextTagFog[], gTextTagEnd[];
void text_load_and_parse(void *a0, void *a1);

/* Applies the shade mode's setting to the object's +0x4C block. Each mode picks its own
 * table; mode 3 also sets gWeatherParam. Then always applies the final table. */
/* Loads the weather text tables into the owner's +0x4C block for the current gShadeMode (day, dusk, night, rain, snow, fog), then always loads the end table. Rain also sets gWeatherParam. */ void applyShadeModeTables(u8 *owner)
{
    text_load_and_parse(owner + 0x4C, gTextTagStart);
    gWeatherParam = 0;
    switch (gShadeMode) {
    case 0:
        text_load_and_parse(owner + 0x4C, gTextTagDay);
        break;
    case 1:
        text_load_and_parse(owner + 0x4C, gTextTagDusk);
        break;
    case 2:
        text_load_and_parse(owner + 0x4C, gTextTagNight);
        break;
    case 3:
        text_load_and_parse(owner + 0x4C, gTextTagRain);
        gWeatherParam = 0xD;
        break;
    case 4:
        text_load_and_parse(owner + 0x4C, gTextTagSnow);
        break;
    case 5:
        text_load_and_parse(owner + 0x4C, gTextTagFog);
        break;
    }
    text_load_and_parse(owner + 0x4C, gTextTagEnd);
}
