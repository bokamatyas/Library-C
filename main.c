#include "main.h"

int main(void) {
    List* bookList = initBooksModule();
    List* readerList = initReadersModule();
    List* loanList = initLoanModule();
    mainMenu(bookList, readerList, loanList);
    return 0;
}