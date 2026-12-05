#include "common.h"

extern void func_80015420();
extern void car_race_position_update();
extern void car_race_event_update();
extern void stream_update_slot();
extern void objHandleSoundEvent();
extern void updateSfxVolume();
void *gZoneEntryHandlers[7] = { car_race_position_update, car_race_event_update, func_80015420, stream_update_slot, updateSfxVolume, objHandleSoundEvent, func_80015420 };
