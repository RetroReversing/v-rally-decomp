#include "common.h"

void stream_fill_envelope(int a, int b);
/* Fills the envelope row for channel 2 from the given track. */
void streamFillEnvelopeChannel2(int track) { stream_fill_envelope(track, 2); }
