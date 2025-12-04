#ifndef LOANS_H
#define LOANS_H

#include  "dll.h"
#include  "loan.h"
#include  "book.h"
#include  "reader.h"
#include "utils.h"
#include  "io.h"
#include "common.h"
#include "error_handler.h"
#include <time.h>

List* initLoanModule();
bool addLoan(List* loanList, const List* bookList, const List* readerList);
bool returnLoan(List* loanList, const List* bookList, const List* readerList);
void printLoan(Loan* l);
bool listLoans(const List* loanList, bool clearInput);
void closeLoanModule(List* loanList);

#endif
