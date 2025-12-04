#include "utils.h"

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void colorPrintf(Color const color, const char *fmt, ...) {
    va_list args;
    printf("\033[%dm", color);
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\033[0m");
}

void generalPrintf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    colorPrintf(COLOR_CYAN, fmt, args);
    va_end(args);
}

void errorPrintf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    colorPrintf(COLOR_RED, fmt, args);
    va_end(args);
}

void successPrintf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    colorPrintf(COLOR_GREEN, fmt, args);
    va_end(args);
}

void pressEnterToContinue() {
    colorPrintf(COLOR_YELLOW, "Nyomjon Entert a folytatashoz...");
    getchar();
}

char* readInput() {
    const size_t maxLen = 1024;
    char* buffer = malloc(maxLen);
    if (!buffer) return NULL;

    if (!fgets(buffer, (int)maxLen, stdin)) {
        free(buffer);
        return NULL;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    if (strcmp(buffer, "exit") == 0) {
        free(buffer);
        return NULL;
    }

    return buffer;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void toLowerStrCopy(char *dest, const char *src) {
    while (*src) {
        *dest++ = (char)tolower((unsigned char)*src++);
    }
    *dest = '\0';
}
int toInt(const char *src) {
    char *end;
    const long v = strtol(src, &end, 10);
    return (end != src) ? (int)v : -1;
}
