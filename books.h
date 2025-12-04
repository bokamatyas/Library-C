#ifndef BOOKS_H
#define BOOKS_H

#include "book.h"
#include  "dll.h"
#include "utils.h"
#include "common.h"
#include "io.h"
#include "search.h"
#include "error_handler.h"
#include "validation.h"

List* initBooksModule();
bool addBook(List* bookList);
bool modifyBook(const List* bookList, const List* loanList);
bool deleteBook(List* bookList, const List* loanList);
void printBook(const Book* b);
bool listBooks(const List* bookList, bool clearInput);
void closeBooksModule(List* bookList);

#endif
