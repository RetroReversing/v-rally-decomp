#include "common.h"

void order_state_init(void);
void stream_init_head_node(void);
s32 stream_alloc_record(void);
void streamCtlReset(void);
extern char gOrderState[];
extern char stream_state[];

/* Re-initialises the order and stream state (called from game_main), then clears the
 * 16-bit fields at stream_state+0x6C62 and gOrderState+0x7302. */
void resetOrderAndStreamState(void) {
    order_state_init();
    stream_init_head_node();
    stream_alloc_record();
    streamCtlReset();
    *(s16 *)(stream_state + 0x6C62) = 0;
    *(s16 *)(gOrderState + 0x7302) = 0;
}
