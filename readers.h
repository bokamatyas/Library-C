#ifndef READERS_H
#define READERS_H

#include "common.h"
#include "reader.h"
#include  "dll.h"
#include "utils.h"
#include  "menu.h"
#include "search.h"


List* initReadersModule();
bool addReader(List* readerList);
bool modifyReader(const List* readerList, const List* loanList);
bool deleteReader(List* readerList, const List* loanList);
void printReader(const Reader* r);
bool listReaders(const List* readerList, bool clearInput);
void closeReadersModule(List* readerList);

#endif
