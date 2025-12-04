#ifndef LOAN_H
#define LOAN_H

#include "common.h"
#include <stdbool.h>
#include <time.h>


typedef struct Loan {
    char *isbn;
    char *email;
    time_t startTime;
    time_t endTime;
} Loan;

Loan* createLoan(
    const char* isbn,
    const char* email,
    time_t startTime,
    time_t endTime
);

void freeLoan(void* data);

#endif
