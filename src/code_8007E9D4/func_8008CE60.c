#include "common.h"

typedef struct {
	u16     type;
	u8      status;
	u8	errno;
} OSContStatus;

typedef struct
{
      u8 dummy;
      u8 txsize;
      u8 rxsize;
      u8 cmd;
      u8 typeh;
      u8 typel;
      u8 status;
      u8 dummy1;
} __OSContRequesFormat;

typedef struct
{
      u32 ramarray[15];
      u32 pifstatus;
} OSPifRam;

extern OSPifRam __osPifBuf;
extern u8 __osMaxControllers;

/* Reads the init/status response for each controller channel (__osMaxControllers
 * channels) from the PIF buffer. Each channel's type and status go into
 * data[ch]; channels with no error set their bit in *pattern. */
/* Reads the init/status response for each controller channel from the PIF buffer into statusData, and sets the bit for each channel with no error in *connectedBits. */ void contGetInitData(u8* connectedBits, OSContStatus* statusData) {
    u8* pifPtr;
    __OSContRequesFormat reqFormat;
    int i;
    u8 bits = 0;

    pifPtr = (u8*)&__osPifBuf;

    for (i = 0; i < __osMaxControllers; i++, pifPtr += sizeof(reqFormat), statusData++) {
        reqFormat = *((__OSContRequesFormat*)pifPtr);
        statusData->errno = ((( reqFormat ).rxsize & 0xC0 ) >> 4) ;

        if (statusData->errno != 0) {
            continue;
        }

        statusData->type = ((reqFormat.typel << 8) | reqFormat.typeh);
        statusData->status = reqFormat.status;
        bits |= (1 << i);
    }
    *connectedBits = bits;
}
