#include "common.h"

s32 stream_check_buttons(s32, s32);
s32 input_get_buttons(s32);
s32 pad_port_disconnected(s32);
extern s32 gRecordTimeScale;
extern s32 D_800A18D0;
extern u8 gRecordSaveChoice[];
extern volatile u8 D_800C83C5;
extern u16 D_800C8240[];
extern void *gRecords;

/* Handles the pending record-save choice in gRecordSaveChoice: each choice is tested
 * against the matching argument, and the last one also sets the record flag bits in
 * flagBits once it is confirmed. Any other choice cancels the save. */
void recordSaveChoiceHandle(s32 choice0, s32 choice1, s32 choice2, s32 choice3, s32 flagBits) {
    s32 buttons;
    u16 recFlags;

    if (pad_port_disconnected(0) != 0) {
        buttons = input_get_buttons(0);
        switch (gRecordSaveChoice[0]) {
        case 0:
            stream_check_buttons(buttons, choice0);
            return;
        case 1:
            stream_check_buttons(buttons, choice1);
            return;
        case 2:
            stream_check_buttons(buttons, choice2);
            return;
        case 3:
            if (stream_check_buttons(buttons, choice3) != 0) {
                recFlags = *(u16 *)((u8 *)gRecords + 0x2C);
                if (recFlags & 0x8000) {
                    gRecordSaveChoice[0] = 0U;
                    D_800A18D0 |= flagBits;
                    D_800C83C5 = (s8) gRecordTimeScale;
                    return;
                }
                *(u16 *)((u8 *)gRecords + 0x2C) = (u16) (recFlags | flagBits);
                gRecordSaveChoice[0] = 0U;
                D_800C8240[0] = (u16) (D_800C8240[0] | flagBits);
                D_800C83C5 = (s8) gRecordTimeScale;
                return;
            }
            break;
        default:
            gRecordSaveChoice[0] = 0U;
            D_800C83C5 = (s8) gRecordTimeScale;
            break;
        }
    }
}
