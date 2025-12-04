#ifndef READER_H
#define READER_H

#include <stdbool.h>
#include "common.h"

typedef struct Reader {
    char *name;
    char *email;
    bool has_active_loan;
} Reader;

Reader* createReader(const char* name, const char* email, bool has_active_loan);
void freeReader(void* data);

#endif
