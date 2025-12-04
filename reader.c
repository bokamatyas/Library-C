#include "reader.h"

void freeReader(void* data) {
    Reader* r = data;
    free(r->name);
    free(r->email);
    free(r);
}

Reader* createReader(
    const char* name,
    const char* email,
    const bool has_active_loan
    ) {
    Reader* r = malloc(sizeof(Reader));
    if (!r) return NULL;

    r->name = strdup(name);
    r->email = strdup(email);
    r->has_active_loan = has_active_loan;

    return r;
}