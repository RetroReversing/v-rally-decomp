#include "common.h"

char *getRecordValueFromRange(int a, int b);
/* Looks up the record for recordKey/rangeKey and stores two status bytes at offsets 9 and 0xA. */
/* Looks up the record for recordKey and rangeKey (masked to 16 bits), then stores status at record+9 and flags at record+0xA. */ void setRecordStatus(int recordKey, int rangeKey, char status, char flags) { char *rec = getRecordValueFromRange(recordKey, rangeKey & 0xFFFF); rec[9] = status; rec[0xA] = flags; }
