#include "common.h"

extern char gOrderState[];

s32 pad_port_disconnected(s32);
s32 cont_port_is_connected(s32, s32);
s32 controllerSlotCompleteRequest(s32, s32, s32);

/* For each of the four controller ports, clears its 16-byte slot at gOrderState+0x2394.
 * If the port passes pad_port_disconnected, and cont_port_is_connected reports state 1 for it, the port's
 * flag is set through controllerSlotCompleteRequest(port, 2, 1). */
/* For each of the four controller ports, clears its 16-byte slot at gOrderState+0x2394. If the port is connected (pad_port_disconnected is false and cont_port_is_connected(port, 2) is nonzero), its flag is set through controllerSlotCompleteRequest(port, 2, 1). */ /* For each of the four controller ports, clears its 16-byte slot at gOrderState+0x2394. If the port passes pad_port_disconnected and cont_port_is_connected reports state 1 for it, the port's flag is set through controllerSlotCompleteRequest(port, 2, 1). */ void controllerUpdatePortSlots(void) {
    u8 i;
    u32 port;

    i = 0;
    do {
        port = i;
        *(s32 *)(gOrderState + 0x2394 + (port << 4)) = 0;
        if (pad_port_disconnected(port) != 0) {
            if (cont_port_is_connected(port, 2) != 0) {
                controllerSlotCompleteRequest(port, 2, 1);
            }
        }
        i++;
    } while (i < 4);
}
