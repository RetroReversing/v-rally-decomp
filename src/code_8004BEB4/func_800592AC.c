#include "common.h"

extern u8 *gSelectState;
void *listAdvance(u32,void *);
/* Returns the index-th entry of the select list stored at gSelectState+12. */ void *selectGetEntry(u32 index) {
  return listAdvance(index, *(void **)(gSelectState+12)); }
