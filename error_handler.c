#include "error_handler.h"

void clearErrorLines(const int n) {
    for (int i = 0; i < n; ++i) {
        printf("\033[1A");
        printf("\033[2K");
    }
}
