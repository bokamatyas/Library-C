#ifndef IO_H
#define IO_H

#include "common.h"
#include  "dll.h"
#include  "book.h"
#include  "reader.h"
#include  "loan.h"
#include "utils.h"
#include <stdlib.h>

void readBooksFromFile(List* bookList);
void writeBooksIntoFile(const List* bookList);
void readReadersFromFile(List* readerList);
void writeReadersIntoFile(const List* readerList);
void readLoansFromFile(List* loanList);
void writeLoansIntoFile(const List* loanList);

#endif //IO_H