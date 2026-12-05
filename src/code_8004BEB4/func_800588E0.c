#include "common.h"

extern char gLoadMenuSectionKey[];
void text_load_and_parse(int a, char *b);
void loadMenuSlotTextures(void);

/* Loads and parses text for the given name, then updates the selection display. */
/* Loads the text file textFileId, parses the LOADMENU section, then refreshes the menu slot textures. */ void menuLoadTextAndRefresh(int textFileId) { text_load_and_parse(textFileId, gLoadMenuSectionKey); loadMenuSlotTextures(); }
