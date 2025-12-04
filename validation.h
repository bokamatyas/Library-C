#ifndef VALIDATION_H
#define VALIDATION_H

#include "common.h"
#include <stddef.h>
#include <ctype.h>
#include "dll.h"
#include "book.h"
#include "reader.h"

void trim(char* s);
bool validateISBN(const char* isbn);
bool validateDate(const char* s);
bool validateEmail(const char* email);
bool validateUniqueISBN(const List* bookList, const char* isbn);
bool validateUniqueEmail(const List* readerList, const char* email);

#endif
