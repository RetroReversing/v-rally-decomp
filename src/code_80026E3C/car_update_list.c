#include "common.h"

s32 car_set_sfx_params(void *);
void car_fix_path_ends(void *);
void blendLinkedObjectBytes(void *);
void updateCarRouteList(void *);
void updateCarSpeedLimits(void *);
void UpdateRecordTimers(void);
void updateCarRecordLevels(void *);
void carUpdateStateOffsets(void *);
void car_reset_path_timers(void *);
void statBarsUpdate(void *);

/* Runs the per-car update over the circular car list starting at head, choosing a
 * handler by the car's path point (x and y past 0xFB mean an edge), then the list-wide steps. */
void car_update_list(void *head) {
    void *car;
    s16 x;
    s16 y;
    u8 *p;

    car = head;
    do {
        if (car_set_sfx_params(car) == 0) {
            p = *(u8 **)((u8 *)car + 0x78);
            x = *(s16 *)(p + 4);
            y = *(s16 *)(p + 6);
            if (x >= 0xFB && y >= 0xFB) {
                carUpdateStateOffsets(car);
            } else if (x >= 0xFB) {
                statBarsUpdate(car);
            } else if (y >= 0xFB) {
                updateCarRecordLevels(car);
            } else {
                car_reset_path_timers(car);
            }
        }
        car = *(void **)((u8 *)car + 0x5C);
    } while (car != head && car != NULL);
    blendLinkedObjectBytes(head);
    updateCarRouteList(head);
    car_fix_path_ends(head);
    updateCarSpeedLimits(head);
    UpdateRecordTimers();
}
