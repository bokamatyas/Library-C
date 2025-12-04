#ifndef UTILS_H
#define UTILS_H

#include "common.h"
#include <stdarg.h>

typedef enum {
    COLOR_RESET = 0,
    COLOR_RED = 31,
    COLOR_GREEN = 32,
    COLOR_YELLOW = 33,
    COLOR_BLUE = 34,
    COLOR_MAGENTA = 35,
    COLOR_CYAN = 36,
    COLOR_WHITE = 37
} Color;

void clearScreen();
void colorPrintf(Color color, const char *fmt, ...);
void generalPrintf(const char *fmt, ...);
void errorPrintf(const char *fmt, ...);
void successPrintf(const char *fmt, ...);
void pressEnterToContinue();
char* readInput();
void clearInputBuffer();
void toLowerStrCopy(char *dest, const char *src);
int toInt(const char *src);

#endif //UTILS_H