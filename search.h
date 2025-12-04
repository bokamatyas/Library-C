#ifndef SEARCH_H
#define SEARCH_H

#include "common.h"
#include "dll.h"
#include "utils.h"
#include "book.h"
#include "reader.h"
#include "loan.h"
#include "books.h"

List* searchBookCore(const List* bookList, char* searchParam);
List* searchReaderCore(const List* readerList, char* searchParam);
List* searchLoanCore(const List* loanList, char* searchParam);
bool searchBook(const List* bookList);
bool searchReader(const List* readerList);
bool searchLoan(const List* loanList);

#endif
