#include "common.h"
#include "loans.h"

List* initLoanModule() {
    List* loanList = listCreate(freeLoan);
    readLoansFromFile(loanList);
    return loanList;
}
bool addLoan(List* loanList, const List* bookList, const List* readerList) {
    clearScreen();

    const Node* current = NULL;
    Book* b = NULL;

    char *isbn = NULL, *email = NULL;
    generalPrintf("---Kerem a kolcsonzes adatait---\n");
    colorPrintf(COLOR_YELLOW, "(Barmikor irjon 'exit'-et a megszakitashoz)\n");

    while (1) {
        generalPrintf("\tKolcsonozni kivant ISBN: ");
        isbn = readInput();

        if (!isbn) {
            return false;
        };

        current = bookList->head;
        while (current != NULL && strcmp(((Book*)current->data)->isbn, isbn) != 0) {
            current = current->next;
        }

        if (current == NULL) {
            free(isbn);
            errorPrintf("A konyv nem talalhato!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }
        if (((Book*)current->data)->available == 0) {
            free(isbn);
            errorPrintf("Nincs szabad peldany!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        b = (Book*)current->data;
        break;
    }

    while (1) {
        generalPrintf("\tOlvaso email cime: "); email = readInput();
        if (!email) {
            free(isbn);
            return false;
        };

        current = readerList->head;
        while (current != NULL && strcmp(((Reader*)current->data)->email, email) != 0) {
            current = current->next;
        }

        if (current == NULL) {
            free(email);
            errorPrintf("Az olvaso nem talalhato!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }
        if (((Reader*)current->data)->has_active_loan) {
            free(email);
            errorPrintf("Az olvasonak mar van kolcsonzese!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        break;
    }

    ((Reader*)current->data)->has_active_loan = true;
    b->available--;

    const time_t startTime = time(NULL);
    Loan* loan = createLoan(
        isbn,
        email,
        startTime,
        startTime + 30 * 24 * 60 * 60
    );
    listAppend(loanList, loan);

    free(isbn);
    free(email);
    return true;
}
bool returnLoan(List* loanList, const List* bookList, const List* readerList) {
    clearScreen();

    Node* current = NULL;

    generalPrintf("---Kerem a kolcsonzes adatait---\n");
    colorPrintf(COLOR_YELLOW, "(Barmikor irjon 'exit'-et a megszakitashoz)\n");
    generalPrintf("\tKolcsonozo email cime: ");
    char *email = readInput();

    if (!email) {
        return false;
    }

    current = readerList->head;
    while (current != NULL && strcmp(((Reader*)current->data)->email, email) != 0) {
        current = current->next;
    }

    if (current == NULL) {
        free(email);
        errorPrintf("\nAz olvaso nem talalhato!\n");
        pressEnterToContinue();
        clearScreen();
        return false;
    }
    if (!((Reader*)current->data)->has_active_loan) {
        free(email);
        errorPrintf("\nAz olvasonak nincs kolcsonzese!\n");
        pressEnterToContinue();
        clearScreen();
        return false;
    }

    ((Reader*)current->data)->has_active_loan = false;

    current = loanList->head;
    while (current != NULL && strcmp(((Loan*)current->data)->email, email) != 0) {
        current = current->next;
    }

    char isbn[11];
    if (current != NULL) {
        strcpy(isbn, ((Loan*)current->data)->isbn);
        listRemove(loanList, current);
    }
    current = bookList->head;
    while (current != NULL && strcmp(((Book*)current->data)->isbn, isbn) != 0) {
        current = current->next;
    }
    if (current != NULL)
        ((Book*)current->data)->available++;

    free(email);
    return true;
}

void printLoan(Loan* l) {
    char buffer[11];
    generalPrintf("\tKolcsonzott ISBN: ");
    printf("%s\n", l->isbn);
    generalPrintf("\tKolcsonzo email cime: ");
    printf("%s\n", l->email);
    const struct tm* tm_info = localtime((time_t*)&l->startTime);
    strftime(buffer, sizeof(buffer), "%Y.%m.%d", tm_info);
    generalPrintf("\tKolcsonzes kezdete: ");
    printf("%s\n", buffer);
    tm_info = localtime((time_t*)&l->endTime);
    strftime(buffer, sizeof(buffer), "%Y.%m.%d", tm_info);
    generalPrintf("\tLejarat: ");
    printf("%s\n", buffer);
}


bool listLoans(const List* loanList, const bool clearInput) {
    if (clearInput) {
        clearScreen();
    }
    if (loanList->size == 0)
        clearInput ?
            errorPrintf("\nNincsenek jegyzett kolcsonzesek!\n") :
            errorPrintf("\nNem talalhato kolcsonzes ilyen parameterekkel!\n");
    else {
        int pos = 0;
        generalPrintf("---Kolcsonzesek listazasa---\n");
        colorPrintf(COLOR_CYAN, "(Osszesen: %zu db)\n", loanList->size);
        const Node* current = loanList->head;
        while (current) {
            colorPrintf(COLOR_MAGENTA, "[%d. Kolcsonzes]\n", pos+1);
            printLoan(current->data);
            current = current->next;
            pos++;
        }
    }

    return true;
}
void closeLoanModule(List* loanList) {
    writeLoansIntoFile(loanList);
    listDestroy(loanList);
};
