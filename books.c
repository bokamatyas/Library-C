#include "books.h"

List* initBooksModule() {
    List* bookList = listCreate(freeBook);
    readBooksFromFile(bookList);
    return bookList;
}

bool addBook(List* bookList) {
    clearScreen();

    generalPrintf("---Kerem a konyv adatait---\n");
    colorPrintf(COLOR_YELLOW, "(Barmikor irjon 'exit'-et a megszakitashoz)\n");

    char *isbn = NULL, *title = NULL, *author = NULL, *genre = NULL, *release = NULL;

    while (1) {
        generalPrintf("\tISBN: ");
        isbn = readInput();
        if (!isbn) {
            free(isbn);
            return false;
        }

        if (isbn[0] == '\0') {
            free(isbn);
            errorPrintf("ISBN nem lehet ures.\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        if (!validateISBN(isbn)) {
            free(isbn);
            errorPrintf("ISBN nem megfelelo formatumu!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        if (!validateUniqueISBN(bookList, isbn)) {
            free(isbn);
            errorPrintf("ISBN mar letezik!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        break;
    }

    while (1) {
        generalPrintf("\tCim: ");
        title = readInput();
        if (!title) {
            free(isbn);
            return false;
        }

        if (title[0] == '\0') {
            free(title);
            errorPrintf("A cim nem lehet ures.\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        break;
    }

    generalPrintf("\tSzerzo: ");
    author = readInput();
    if (!author) {
        free(isbn);
        free(title);
        return false;
    }
    generalPrintf("\tMufaj: ");
    genre = readInput();
    if (!genre) {
        free(isbn);
        free(title);
        free(author);
        return false;
    }
    if (strcmp(author, "") == 0) author[0] = '-';
    if (strcmp(genre, "") == 0) genre[0] = '-';

    while (1) {
        generalPrintf("\tKiadas datuma (EEEE.HH.NN): ");
        release = readInput();
        if (!release) {
            free(isbn);
            free(title);
            free(author);
            free(genre);
            return false;
        }

        if (!validateDate(release)) {
            free(release);
            errorPrintf("A datum nem megfelelo formatumu!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        break;
    }
    if (strcmp(release, "") == 0) release[0] = '-';

    Book* b = createBook(
        isbn,
        title,
        author,
        genre,
        release,
        1,
        1
    );
    listAppend(bookList, b);
    free(isbn);
    free(title);
    free(author);
    free(genre);
    free(release);
    return true;
}
bool modifyBook(const List* bookList, const List* loanList) {
    clearScreen();

    char *isbn = NULL,
    *title = NULL,
    *author = NULL,
    *genre = NULL,
    *release = NULL,
    *amount = NULL;
    const Node* current = NULL;

    while (1) {
        generalPrintf("---Konyv modositsa---\n");
        colorPrintf(COLOR_YELLOW, "(Barmikor irjon 'exit'-et a megszakitashoz)\n");
        generalPrintf("\tISBN: ");
        char* sought_isbn = readInput();
        if (!sought_isbn) {
            return false;
        }

        current = bookList->head;
        while (current != NULL &&
               strcmp(((Book*)current->data)->isbn, sought_isbn) != 0)
        {
            current = current->next;
        }

        if (current == NULL) {
            free(sought_isbn);
            errorPrintf("\nA konyv nem talalhato!\n");
            pressEnterToContinue();
            clearScreen();
            continue;
        }

        free(sought_isbn);
        break;
    }

    clearErrorLines(1);
    printBook(current->data);
    generalPrintf("\n---Kerem a modositott konyv adatait---\n");

    while (1) {
        generalPrintf("\tISBN: ");
        isbn = readInput();
        if (!isbn) {
            return false;
        };

        if (isbn[0] == '\0') {
            free(isbn);
            errorPrintf("ISBN nem lehet ures.\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        if (!validateISBN(isbn)) {
            free(isbn);
            errorPrintf("ISBN nem megfelelo formatumu!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        if (strcmp(((Book*)current->data)->isbn, isbn) != 0 && !validateUniqueISBN(bookList, isbn)) {
            free(isbn);
            errorPrintf("ISBN mar letezik!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        break;
    }

    while (1) {
        generalPrintf("\tCim: ");
        title = readInput();
        if (!title) {
            free(isbn);
            return false;
        }
        if (title[0] == '\0') {
            free(title);
            errorPrintf("A cim nem lehet ures.\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        break;
    }

    generalPrintf("\tSzerzo: ");
    author = readInput();

    if (!author) {
        free(isbn);
        free(title);
        return false;
    }

    generalPrintf("\tMufaj: ");
    genre = readInput();

    if (!genre) {
        free(isbn);
        free(title);
        free(author);
        return false;
    }
    if (strcmp(author, "") == 0)
        author[0] = '-';
    if (strcmp(genre, "") == 0)
        genre[0] = '-';

    while (1) {
        generalPrintf("\tKiadas datuma (EEEE.HH.NN): "); release = readInput();
        if (!release) {
            free(isbn);
            free(title);
            free(author);
            free(genre);
            return false;
        };

        if (!validateDate(release)) {
            free(release);
            errorPrintf("A datum nem megfelelo formatumu!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        break;
    }
    if (strcmp(release, "") == 0)
        release[0] = '-';

    int amountInt = 0;
    int loanedAmount = 0;
    while (1) {
        generalPrintf("\tPeldanyok szama: "); amount = readInput();
        if (!amount) {
            free(isbn);
            free(title);
            free(author);
            free(genre);
            free(release);
            return false;
        };

        amountInt = toInt(amount);
        if (amountInt <= 0) {
            free(amount);
            errorPrintf("A mennyiseg legyen pozitiv!\n");
            pressEnterToContinue();
            clearErrorLines(3);
            continue;
        }

        List* relevantLoans =
            searchLoanCore(loanList, ((Book*)current->data)->isbn);
        loanedAmount = (int)relevantLoans->size;

        if (loanedAmount > amountInt) {
            free(amount);
            colorPrintf(COLOR_RED,
                         "\nEbbol a konyvbol %zu db kolcsonben van!\n"
                         "Ennel kevesebb nem lehet a keszlet!\n",
                         relevantLoans->size);
            listDestroy(relevantLoans);
            pressEnterToContinue();
            clearErrorLines(5);
            continue;
        }

        const Node* l = relevantLoans->head;
        while (l) {
            strcpy(((Loan*)l->data)->isbn, isbn);
            l = l->next;
        }

        listDestroy(relevantLoans);
        break;
    }

    Book* b = current->data;
    free(b->isbn);
    b->isbn = strdup(isbn);
    free(b->title);
    b->title = strdup(title);
    free(b->author);
    b->author = strdup(author);
    free(b->genre);
    b->genre = strdup(genre);
    free(b->release_date);
    b->release_date = strdup(release);
    b->amount = amountInt;
    b->available = amountInt - loanedAmount;

    free(isbn);
    free(title);
    free(author);
    free(genre);
    free(release);
    free(amount);
    return true;
}

bool deleteBook(List* bookList, const List* loanList) {
    clearScreen();

    char *isbn = NULL;
    Node* current = NULL;

    while (1) {
        generalPrintf("---Konyv torlese---\n");
        colorPrintf(COLOR_YELLOW, "(Barmikor irjon 'exit'-et a megszakitashoz)\n");
        generalPrintf("\tISBN: ");
        isbn = readInput();

        if (!isbn) {
            return false;
        }

        current = bookList->head;
        while (current != NULL && strcmp(((Book*)current->data)->isbn, isbn) != 0) {
            current = current->next;
        }

        if (current == NULL) {
            free(isbn);
            errorPrintf("\nA konyv nem talalhato!\n");
            pressEnterToContinue();
            clearScreen();
            continue;
        };

        List* relevantLoans =
           searchLoanCore(loanList, ((Book*)current->data)->isbn);

        if (relevantLoans->size != 0) {
            free(isbn);
            listDestroy(relevantLoans);
            errorPrintf("\nA konyvre van bejegyezve kolcsonzes!\n");
            pressEnterToContinue();
            clearScreen();
            continue;
        };

        listRemove(bookList, current);
        listDestroy(relevantLoans);

        break;
    }

    free(isbn);
    return true;
}
void printBook(const Book* b) {
    generalPrintf("\tISBN: ");
    printf("%s\n", b->isbn);
    generalPrintf("\tCim: ");
    printf("%s\n", b->title);
    generalPrintf("\tSzerzo: ");
    printf("%s\n", b->author);
    generalPrintf("\tMufaj: ");
    printf("%s\n", b->genre);
    generalPrintf("\tKiadas datuma: ");
    printf("%s\n", b->release_date);
    generalPrintf("\tPeldanyok: ");
    printf("%d db\n", b->amount);
    generalPrintf("\tSzabad peldanyok: ");
    printf("%d db\n", b->available);
}
bool listBooks(const List* bookList, const bool clearInput) {
    if (clearInput) {
        clearScreen();
    }
    if (bookList->size == 0)
        clearInput ?
            errorPrintf("Nincsenek konyvek a listaban!\n") :
            errorPrintf("Nem talalhato konyv ilyen parameterekkel!\n");
    else {
        int pos = 0;
        generalPrintf("---Konyvek listazasa---\n");
        colorPrintf(COLOR_CYAN, "(Osszesen: %zu db)\n", bookList->size);
        const Node* current = bookList->head;
        while (current) {
            colorPrintf(COLOR_MAGENTA, "[%d. Konyv]\n", pos+1);
            printBook(current->data);
            current = current->next;
            pos++;
        }
    }

    return true;
}

void closeBooksModule(List* bookList) {
    writeBooksIntoFile(bookList);
    listDestroy(bookList);
}
