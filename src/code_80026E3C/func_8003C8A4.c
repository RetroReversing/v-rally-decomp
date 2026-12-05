#include "common.h"

s32 setVoiceChannelGains(void *, s32, s32);
s32 format_to_buffer(void *, void *, s32);
extern u8 gPlaceText[];
extern u8 gPlaceFormatString[];
extern u8 *gCamera;

/* Updates a race HUD element from the camera's target. While the target's 0x300 flags are clear, it
 * shows the target's place (formatting the digits the first time), and otherwise it flags the element
 * as hidden (bit 4 of the HUD flags, cleared on the visible path). */
/* Shows the camera target's race place on the HUD element, formatting the digits on first use. Hides the element when the target's 0x300 flags are set. */ void updateRacePlaceHud(void *hud) {
    s32 placeNum;
    u8 *targetCar;
    s32 hudFlags;

    targetCar = *(u8 **)(gCamera + 0x24);
    if (targetCar != NULL) {
        hudFlags = *(s32 *)(((u8 *)hud) + 0x80) & ~4;
        *(s32 *)(((u8 *)hud) + 0x80) = hudFlags;
        if (!(*(s32 *)(targetCar + 0x14) & 0x300)) {
            placeNum = *(s32 *)(*(u8 **)(targetCar + 0x6C) + 0x10);
            if (*(u16 *)(((u8 *)hud) + 0x78) == 0) {
                format_to_buffer(gPlaceText, gPlaceFormatString, (s16) placeNum);
            }
            setVoiceChannelGains(((u8 *)hud), (s16) placeNum, 1 - *(u16 *)(((u8 *)hud) + 0x78));
            *(s16 *)(((u8 *)hud) + 0x7A) = gPlaceText[*(u16 *)(((u8 *)hud) + 0x78)] - 0x30;
            return;
        }
        *(s32 *)(((u8 *)hud) + 0x80) = hudFlags | 4;
    }
}
