#include "common.h"

/* Fills the 8-short record `out` from the source rectangle `src` (x at [0], y at [1], width
 * at [2], height at [3]): the top-left and bottom-right corners in 2x units, then the two
 * 0x1FF/0 limit pairs. */
/* Fills an 8-short clip-limit record from a rect (x, y, w, h): corners in 2x units, then the 0x1FF/0 limit pairs. */ void viewRectToLimits(s16 *limits, s16 *rect) {
    limits[0] = rect[2] * 2;
    limits[1] = rect[3] * 2;
    limits[2] = 0x1FF;
    limits[3] = 0;
    limits[4] = rect[2] * 2 + rect[0] * 4;
    limits[5] = rect[3] * 2 + rect[1] * 4;
    limits[6] = 0x1FF;
    limits[7] = 0;
}
