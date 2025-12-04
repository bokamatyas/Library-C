#include "search.h"

#include "loans.h"
#include "readers.h"

List* searchBookCore(const List* bookList, char* searchParam) {
    toLowerStrCopy(searchParam, searchParam);
    List* soughtList = listCreate(NULL);
    const Node* current = bookList->head;

    while (current) {
        Book* b = current->data;

        char* isbnLower = (char*)malloc(strlen(b->isbn)+1);
        toLowerStrCopy(isbnLower,  b->isbn);
        char* titleLower = (char*)malloc(strlen(b->title)+1);
        toLowerStrCopy(titleLower,  b->title);
        char* authorLower = (char*)malloc(strlen(b->author)+1);
        toLowerStrCopy(authorLower, b->author);
        char* genreLower = (char*)malloc(strlen(b->genre)+1);
        toLowerStrCopy(genreLower,  b->genre);
        char* dateLower = (char*)malloc(strlen(b->release_date)+1);
        toLowerStrCopy(dateLower,   b->release_date);

        if (strstr(isbnLower,   searchParam) ||
            strstr(titleLower,  searchParam) ||
            strstr(authorLower, searchParam) ||
            strstr(genreLower,  searchParam) ||
            strstr(dateLower,   searchParam))
        {
            listAppend(soughtList, b);
        }

        free(isbnLower);
        free(titleLower);
        free(authorLower);
        free(genreLower);
        free(dateLower);

        current = current->next;
    }
    return soughtList;
}
List* searchReaderCore(const List* readerList, char* searchParam) {
    toLowerStrCopy(searchParam, searchParam);
    List* soughtList = listCreate(NULL);
    const Node* current = readerList->head;

    while (current) {
        Reader* r = current->data;

        char* nameLower = (char*)malloc(strlen(r->name)+1);
        toLowerStrCopy(nameLower,  r->name);
        char* emailLower = (char*)malloc(strlen(r->email)+1);
        toLowerStrCopy(emailLower,  r->email);

        if (strstr(nameLower,   searchParam) ||
            strstr(emailLower,  searchParam)
        )
        {
            listAppend(soughtList, r);
        }

        free(nameLower);
        free(emailLower);

        current = current->next;
    }

    return soughtList;
}

List* searchLoanCore(const List* loanList, char* searchParam) {
    toLowerStrCopy(searchParam, searchParam);
    List* soughtList = listCreate(NULL);
    const Node* current = loanList->head;

    while (current) {
        Loan* l = current->data;

        char* isbnLower = (char*)malloc(strlen(l->isbn)+1);
        toLowerStrCopy(isbnLower,  l->isbn);
        char* emailLower = (char*)malloc(strlen(l->email)+1);
        toLowerStrCopy(emailLower,  l->email);

        if (strstr(isbnLower,   searchParam) ||
            strstr(emailLower,  searchParam)
        )
        {
            listAppend(soughtList, l);
        }

        free(isbnLower);
        free(emailLower);

        current = current->next;
    }

    return soughtList;
}

bool searchBook(const List* bookList) {
    clearScreen();

    generalPrintf("---Konyv keresese---\n");
    colorPrintf(COLOR_YELLOW, "(Barmikor irjon 'exit'-et a megszakitashoz)\n");

    while (1) {
        generalPrintf("\tAdja meg a keresett konyv barmelyik adatat: ");
        char *searchParam = readInput();

        if (!searchParam) {
            return false;
        }
        List* soughtList = searchBookCore(bookList, searchParam);
        listBooks(soughtList, false);

        if (soughtList->size == 0) {
            free(searchParam);
            listDestroy(soughtList);
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        listDestroy(soughtList);
        free(searchParam);
        break;
    }

    return true;
}

bool searchReader(const List* readerList) {
    clearScreen();

    generalPrintf("---Olvaso keresese---\n");
    colorPrintf(COLOR_YELLOW, "(Barmikor irjon 'exit'-et a megszakitashoz)\n");

    while (1) {
        generalPrintf("\tAdja meg a keresett olvaso barmelyik adatat: ");
        char *searchParam = readInput();

        if (!searchParam) {
            return false;
        }
        List* soughtList = searchReaderCore(readerList, searchParam);
        listReaders(soughtList, false);

        if (soughtList->size == 0) {
            free(searchParam);
            listDestroy(soughtList);
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }
        listDestroy(soughtList);
        free(searchParam);
        break;
    }

    return true;
}

bool searchLoan(const List* loanList) {
    clearScreen();

    generalPrintf("---Kolcsonzes keresese---\n");
    colorPrintf(COLOR_YELLOW, "(Barmikor irjon 'exit'-et a megszakitashoz)\n");

    while (1) {
        generalPrintf("\tAdja meg a keresett kolcsonzes barmelyik adatat: ");
        char* searchParam = readInput();

        if (!searchParam) {
            return false;
        }
        List* soughtList = searchLoanCore(loanList, searchParam);
        listLoans(soughtList, false);

        if (soughtList->size == 0) {
            free(searchParam);
            listDestroy(soughtList);
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }
        listDestroy(soughtList);
        free(searchParam);
        break;
    }

    return true;
}