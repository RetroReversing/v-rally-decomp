#include "common.h"

/* Copies n bytes from src to dst, handling overlap by copying backwards from the end. Word-aligned copies
 * use 4-byte moves once dst is aligned. Returns dst. */
void *memCopyBackward(void *dstBase, u8 *srcBase, u32 size) {
    u8 *dst = (u8 *)dstBase + size;
    u32 wordCount;
    u8 *src = srcBase;
    src += size;
    if (((u32)(src-dst)&3) != 0) {
        while(size-- != 0) *--dst = *--src;
    } else if(size != 0) {
#ifdef PORT
        if ((unsigned long)dst & 1) { *--dst = *--src; size--; }
        if(size >= 2 && ((unsigned long)dst & 2)) { src-=2; dst-=2; size-=2; *(u16 *)dst=*(u16 *)src; }
#else
        if ((u32)dst & 1) { *--dst = *--src; size--; }
        if(size >= 2 && ((u32)dst & 2)) { src-=2; dst-=2; size-=2; *(u16 *)dst=*(u16 *)src; }
#endif
        wordCount = size >> 2;
        while(wordCount-- != 0) { src-=4; dst-=4; *(u32 *)dst=*(u32 *)src; }
        if(size & 2) {src-=2;dst-=2;*(u16 *)dst=*(u16 *)src;}
        if(size & 1) dst[-1]=src[-1];
    }
    return dstBase;
}
