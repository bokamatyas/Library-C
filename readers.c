#include "readers.h"

#include "error_handler.h"
#include "io.h"
#include "validation.h"

List* initReadersModule() {
    List* readerList = listCreate(freeReader);
    readReadersFromFile(readerList);
    return readerList;
}
bool addReader(List* readerList) {
    clearScreen();

    char *name = NULL, *email = NULL;
    generalPrintf("---Kerem az olvaso adatait---\n");
    colorPrintf(COLOR_YELLOW, "(Barmikor irjon 'exit'-et a megszakitashoz)\n");

    while (1) {
        generalPrintf("\tNev: ");
        name = readInput();

        if (!name) {
            return false;
        }

        if (name[0] == '\0') {
            free(name);
            errorPrintf("A nev nem lehet ures!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        break;
    }

    while (1) {
        generalPrintf("\tEmail: ");
        email = readInput();

        if (!email) {
            free(name);
            return false;
        };

        if (email[0] == '\0') {
            free(email);
            errorPrintf("Az email nem lehet ures!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        if (!validateEmail(email)) {
            free(email);
            errorPrintf("Az email nem megfelelo formatumu!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        if (!validateUniqueEmail(readerList, email)) {
            free(email);
            errorPrintf("Az email mar letezik!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        break;
    }


    Reader* r = createReader(name, email, false);
    listAppend(readerList, r);

    free(name);
    free(email);
    return true;
}
bool modifyReader(const List* readerList, const List* loanList) {
    clearScreen();

    char *name = NULL, *email = NULL;
    const Node* current = NULL;

    while (1) {
        generalPrintf("---Olvaso modositsa---\n");
        colorPrintf(COLOR_YELLOW, "(Barmikor irjon 'exit'-et a megszakitashoz)\n");
        generalPrintf("\tEmail: ");
        char * sought_email = readInput();

        if (!sought_email) {
            return false;
        }

        current = readerList->head;
        while (current != NULL && strcmp(((Reader*)current->data)->email, sought_email) != 0) {
            current = current->next;
        }

        if (current == NULL) {
            free(sought_email);
            errorPrintf("\nAz olvaso nem talalhato!\n");
            pressEnterToContinue();
            clearScreen();
            continue;
        };

        free(sought_email);
        break;
    }

    clearErrorLines(1);
    printReader(current->data);
    generalPrintf("---Kerem a modositott olvaso adatait---\n");

    while (1) {
        generalPrintf("\tNev: ");
        name = readInput();

        if (!name) {
            return false;
        }

        if (name[0] == '\0') {
            free(name);
            errorPrintf("A nev nem lehet ures!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        break;
    }

    while (1) {
        generalPrintf("\tEmail: ");
        email = readInput();

        if (!email) {
            free(name);
            return false;
        };

        if (email[0] == '\0') {
            free(email);
            errorPrintf("Az email nem lehet ures!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        if (!validateEmail(email)) {
            free(email);
            errorPrintf("Az email nem megfelelo formatumu!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        if (!validateUniqueEmail(readerList, email)) {
            free(email);
            errorPrintf("Az email mar letezik!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        break;
    }

    List* relevantLoans =
            searchLoanCore(loanList, ((Reader*)current->data)->email);
    const Node* l = relevantLoans->head;
    while (l) {
        strcpy(((Loan*)l->data)->email, email);
        l = l->next;
    }
    listDestroy(relevantLoans);

    strcpy(((Reader*)current->data)->name, name);
    strcpy(((Reader*)current->data)->email, email);

    free(name);
    free(email);
    return true;
}

bool deleteReader(List* readerList, const List* loanList) {
    clearScreen();

    char *email = NULL;
    Node* current = NULL;

    while (1) {
        generalPrintf("---Olvaso torlese---\n");
        colorPrintf(COLOR_YELLOW, "(Barmikor irjon 'exit'-et a megszakitashoz)\n");

        generalPrintf("\tEmail: ");
        email = readInput();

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
            continue;
        };

        List* relevantLoans =
           searchLoanCore(loanList, ((Book*)current->data)->isbn);

        if (relevantLoans->size != 0) {
            free(email);
            listDestroy(relevantLoans);
            errorPrintf("\nAz olvasonak van bejegyezve kolcsonzese!\n");
            pressEnterToContinue();
            clearScreen();
            continue;
        }

        listRemove(readerList, current);
        listDestroy(relevantLoans);

        break;
    }

    free(email);
    return true;
}

void printReader(const Reader* r) {
    generalPrintf("\tNev: ");
    printf("%s\n", r->name);
    generalPrintf("\tEmail: ");
    printf("%s\n", r->email);
    generalPrintf("\tVan kolcsonzese: ");
    printf("%s\n", r->has_active_loan ? "Igen" : "Nem");
}

bool listReaders(const List* readerList, const bool clearInput) {
    if (clearInput) {
        clearScreen();
    }

    if (readerList->size == 0)
        clearInput ?
            errorPrintf("Nincsenek konyvek a listaban!\n") :
            errorPrintf("Nem talalhato olvaso ilyen parameterekkel!\n");
    else {
        int pos = 0;
        generalPrintf("---Olvasok listazasa---\n");
        colorPrintf(COLOR_CYAN, "(Osszesen: %zu db)\n", readerList->size);
        const Node* current = readerList->head;
        while (current) {
            colorPrintf(COLOR_MAGENTA, "[%d. Olvaso]\n", pos+1);
            printReader(current->data);
            current = current->next;
            pos++;
        }
    }

    return true;
}
void closeReadersModule(List* readerList) {
    writeReadersIntoFile(readerList);
    listDestroy(readerList);
}
