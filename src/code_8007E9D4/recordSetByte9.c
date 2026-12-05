#include "common.h"

char *getRecordValueFromRange(int a, int b);

/* Sets byte 9 of the record found by getRecordValueFromRange(first, second & 0xFFFF). */
void recordSetByte9(int first, int second, char value) {
    getRecordValueFromRange(first, second & 0xFFFF)[9] = value;
}
