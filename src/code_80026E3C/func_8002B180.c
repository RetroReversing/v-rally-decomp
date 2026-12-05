#include "common.h"

/* Skips blank space (spaces, tabs, commas) and comment lines in a text buffer. A line
   starts a comment with '#' or '//'. Returns the first token position, or end. */
/* Skips blank space and comment lines in a text buffer; returns the first token position, or end. */ char *skipBlankAndComments(char *p, char *end)
{
    s32 ch;

    while (({ s32 inRange=p<end; if (!inRange) return end; inRange; })) {
        top:
        ch = *p;
        if (ch == '\r') {
            do {
                while (*p++ != '\r') {
                    if (!(p < end)) break;
                }
                if (p == end) break;
                p++;
            } while (*p == '\r');
            continue;
        }
        if (ch == '#' || (ch == '/' && p + 1 < end && p[1] == ch)) {
            do {
                while (*p++ != '\r') {
                    if (!(p < end)) break;
                }
                if (p == end) break;
                p++;
            } while (*p == '\r');
            continue;
        }
        {
            s32 blank = *p;
            if (blank == ' ' || blank == '\t' || blank == ',') {
                blank = *p;
                while (blank == ' ' || blank == '\t' || blank == ',') {
                    if (!(p < end)) break;
                    blank = *++p;
                }
            } else {
                return p;
            }
        }
    }
    return end;
}
