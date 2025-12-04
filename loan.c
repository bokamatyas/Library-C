#include "loan.h"

Loan* createLoan(
    const char* isbn,
    const char* email,
    const time_t startTime,
    const time_t endTime
) {
    Loan* l = malloc(sizeof(Loan));
    if (!l) return NULL;

    l->isbn = strdup(isbn);
    l->email = strdup(email);
    l->startTime = startTime;
    l->endTime = endTime;

    return l;
}

void freeLoan(void* data) {
    Loan* l = data;
    free(l->isbn);
    free(l->email);
    free(l);
}