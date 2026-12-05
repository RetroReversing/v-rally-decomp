#include "common.h"

char *skipBlankAndComments(char *, char *);
s32 lookupNameToken(char *, char *);
void parseScriptCommandLine(s32, char *, char *);

/* Parses command lines from text (CR-terminated) until a '[' section header or end.
 * Each command's name is looked up to get its id, then its arguments are parsed and run.
 * Returns the position of the section header, or end. */
/* Parses script command lines from the text (CR-terminated) until a '[' section header or the end; each command is looked up and run. Returns the position of the header or end. */ char *parseScriptUntilSection(char *cursor, char *end) {
    char *nextLine;
    for (;;) {
        cursor = skipBlankAndComments(cursor, end);
        if (cursor >= end || *cursor == '[') {
            return cursor;
        }
        parseScriptCommandLine(lookupNameToken(cursor, end), cursor, end);
        nextLine = cursor;
        do {
            while (*nextLine++ != '\r') {
                if (!(nextLine < end)) {
                    break;
                }
            }
            if (nextLine == end) {
                break;
            }
            nextLine++;
        } while (*nextLine == '\r');
        cursor = nextLine;
    }
}
