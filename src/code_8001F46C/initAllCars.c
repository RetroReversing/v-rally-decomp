#include "common.h"

void car_init_from_stream_record(void *car);
extern void **gCarList;

/* Walks the gCarList linked list (each record's next pointer is at +4) and initialises
 * every car from its stream record. */
void initAllCars(void)
{
    void *car;

    car = *gCarList;
    if (car != NULL) {
        do {
            car_init_from_stream_record(car);
            car = *(void **)((char *)car + 4);
        } while (car != NULL);
    }
}
