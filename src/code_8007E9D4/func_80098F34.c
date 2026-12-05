#include "common.h"

extern u8 gGameState[];
extern u8 *ecvt_digits(s32, s32, s32, s32 *, s32 *);
extern s32 strCpy(u8 *);
extern s32 memcpy(u8 *, u8 *, s32);

/* Formats a floating-point value into outBuf in %g style: numDigits significant digits, with
 * a leading '-' for negatives, trailing zeros removed unless the flag at gGameState+0x6b24
 * is set, and exponent form for large or small magnitudes. Returns outBuf. */
u8 *formatFloatG(s32 valueHi, s32 valueLo, s32 numDigits, u8 *outBuf)
{
    s32 decPos, isNeg;
    u8 *digitStr, *outPtr, *zeroPtr;

    digitStr = ecvt_digits(valueHi, valueLo, numDigits, &decPos, &isNeg);
    outPtr = outBuf;
    if (isNeg) { *outBuf = '-'; outPtr = outBuf + 1; }
    if (decPos == 0x7fffffff) { strCpy(outPtr); return outBuf; }
    if (decPos <= 0) {
        if (decPos >= -3) {
            *outPtr++ = '0';
            *outPtr++ = '.';
            zeroPtr = outPtr;
            if (decPos) do { *zeroPtr++ = '0'; decPos = decPos + 1; } while (decPos);
            memcpy(zeroPtr, digitStr, numDigits);
            outPtr = zeroPtr + numDigits;
stripZeros:
            if (*(s8 *)(gGameState + 0x6b24)) *outPtr = 0;
            else {
                if (((s8 *)outPtr)[-1] == 0x30) do { outPtr--; } while (((s8 *)outPtr)[-1] == 0x30);
                outPtr -= ((s8 *)outPtr)[-1] == 0x2e;
                *outPtr = 0;
            }
            return outBuf;
        }
        goto expFormat;
    }
    if (decPos < numDigits) {
        numDigits--;
        if (numDigits != -1) do {
            *outPtr++ = *digitStr++;
            decPos = decPos - 1;
            if (decPos == 0) *outPtr++ = '.';
            numDigits--;
        } while (numDigits != -1);
        goto stripZeros;
    } else if (numDigits + 1 >= decPos) {
        memcpy(outPtr, digitStr, decPos);
        outPtr[numDigits] = '0';
        if (!*(s8 *)(gGameState + 0x6b24)) outPtr[decPos] = 0;
        else { outPtr[decPos] = '.'; (outPtr + decPos)[1] = 0; }
    } else {
expFormat:
        formatFloatExp(digitStr, numDigits, decPos - 1, outPtr);
    }
    return outBuf;
}
