#ifndef MENU_H
#define MENU_H

#include "dll.h"
#include "debugmalloc.h"

void mainMenu(List* bookList, List* readerList, List* loanList);
void booksMenu(List* bookList, const List* loanList);
void readersMenu(List* readerList, const List* loanList);
void loansMenu(List* loanList, const List* bookList, const List* readerList);
void searchMenu(const List* bookList, const List* readerList, const List* loanList);
void onExit(List* bookList, List* readerList, List* loanList);

#endif
