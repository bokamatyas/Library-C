#include "common.h"
#include "menu.h"

#include "books.h"
#include "readers.h"
#include "loans.h"
#include "search.h"
#include "utils.h"

void mainMenu(List* bookList, List* readerList, List* loanList) {
    do {
        clearScreen();
        generalPrintf("=== KONYVTARI NYILVANTARTO RENDSZER ===\n");
        generalPrintf("\t1. Konyvek kezelese\n");
        generalPrintf("\t2. Olvasok kezelese\n");
        generalPrintf("\t3. Kolcsonzesek kezelese\n");
        generalPrintf("\t4. Kereses\n");
        generalPrintf("\t5. Mentes es kilepes\n");
        generalPrintf("----------------------------------------\n");
        generalPrintf("Valasztas: ");

        char* input = readInput();
        if (!input) continue;
        const int choice = toInt(input);
        free(input);

        if (choice < 1 || choice > 5) {
            continue;
        }

        switch (choice) {
            case 1: booksMenu(bookList, loanList); break;
            case 2: readersMenu(readerList, loanList); break;
            case 3: loansMenu(loanList, bookList, readerList); break;
            case 4: searchMenu(bookList, readerList, loanList); break;
            default:
                clearScreen();
                onExit(bookList, readerList, loanList);
                successPrintf("\nValtozasok mentese es kilepes...\n");
                return;
        }

    } while (1);
}

void booksMenu(List* bookList, const List* loanList) {
    do {
        clearScreen();
        generalPrintf("--- KONYVEK MENU ---\n");
        generalPrintf("\t1. Uj konyv felvetele\n");
        generalPrintf("\t2. Konyv modositasa\n");
        generalPrintf("\t3. Konyv torlese\n");
        generalPrintf("\t4. Osszes konyv listazasa\n");
        generalPrintf("\t0. Vissza a fomenube\n");
        generalPrintf("--------------------\n");
        generalPrintf("Valasztas: ");

        char* input = readInput();
        if (!input) continue;
        const int choice = toInt(input);
        free(input);

        if (choice < 0 || choice > 4) {
            continue;
        }

        switch (choice) {
            case 1:
                if (addBook(bookList)) {
                    successPrintf("\nKonyv sikeresen hozzaadva!\n");
                    pressEnterToContinue();
                }
                break;
            case 2:
                if (modifyBook(bookList, loanList)) {
                    successPrintf("\nKonyv sikeresen modositva!\n");
                    pressEnterToContinue();
                }
                break;
            case 3:
                if (deleteBook(bookList, loanList)) {
                    successPrintf("\nKonyv sikeresen torolve!\n");
                    pressEnterToContinue();
                }
                break;
            case 4:
                if (listBooks(bookList, true))
                    pressEnterToContinue();
                break;
            default: return;
        }
    } while (1);
}

void readersMenu(List* readerList, const List* loanList) {
    do {
        clearScreen();
        generalPrintf("--- OLVASOK MENU ---\n");
        generalPrintf("\t1. Uj olvaso\n");
        generalPrintf("\t2. Olvaso modositasa\n");
        generalPrintf("\t3. Olvaso torlese\n");
        generalPrintf("\t4. Osszes olvaso listazasa\n");
        generalPrintf("\t0. Vissza a fomenube\n");
        generalPrintf("--------------------\n");
        generalPrintf("Valasztas: ");

        char* input = readInput();
        if (!input) continue;
        const int choice = toInt(input);
        free(input);

        if (choice < 0 || choice > 4) {
            continue;
        }

        switch (choice) {
            case 1:
                if (addReader(readerList)) {
                    successPrintf("\nOlvaso sikeresen hozzaadva!\n");
                    pressEnterToContinue();
                } break;
            case 2:
                if (modifyReader(readerList, loanList)) {
                    successPrintf("\nOlvaso sikeresen modositva!\n");
                    pressEnterToContinue();
                } break;
            case 3:
                if (deleteReader(readerList, loanList)) {
                    successPrintf("\nOlvaso sikeresen torolve!\n");
                    pressEnterToContinue();
                } break;
            case 4:
                if (listReaders(readerList, true))
                    pressEnterToContinue();
                break;
            default: return;
        }

    } while (1);
}

void loansMenu(List* loanList, const List* bookList, const List* readerList) {
    do {
        clearScreen();
        generalPrintf("--- KOLCSONZESEK MENU ---\n");
        generalPrintf("\t1. Uj kolcsonzes\n");
        generalPrintf("\t2. Visszavetel\n");
        generalPrintf("\t3. Osszes kolcsonzes listazasa\n");
        generalPrintf("\t0. Vissza a fomenube\n");
        generalPrintf("--------------------\n");
        generalPrintf("Valasztas: ");

        char* input = readInput();
        if (!input) continue;
        const int choice = toInt(input);
        free(input);

        if (choice < 0 || choice > 3) {
            continue;
        }

        switch (choice) {
            case 1:
                if (addLoan(loanList, bookList, readerList)) {
                    successPrintf("\nKolcsonzes sikeresen jegyezve!\n");
                    pressEnterToContinue();
                } break;
            case 2:
                if (returnLoan(loanList, bookList, readerList)) {
                    successPrintf("\nA konyv sikeresen visszaveve!\n");
                    pressEnterToContinue();
                }break;
            case 3:
                if (listLoans(loanList, true)) {
                    pressEnterToContinue();
                }break;
            default: return;
        }
    } while (1);

}

void searchMenu(const List* bookList, const List* readerList, const List* loanList) {
    do {
        clearScreen();
        generalPrintf("--- KERESES MENU ---\n");
        generalPrintf("\t1. Konyv keresese\n");
        generalPrintf("\t2. Olvaso keresese\n");
        generalPrintf("\t3. Kolcsonzes keresese\n");
        generalPrintf("\t0. Vissza a fomenube\n");
        generalPrintf("--------------------\n");
        generalPrintf("Valasztas: ");

        char* input = readInput();
        if (!input) continue;
        const int choice = toInt(input);
        free(input);

        if (choice < 0 || choice > 4) {
            continue;
        }

        switch (choice) {
            case 1:
                if (searchBook(bookList)) {
                    pressEnterToContinue();
                } break;
            case 2:
                if (searchReader(readerList)) {
                    pressEnterToContinue();
                } break;
            case 3:
                if (searchLoan(loanList)) {
                    pressEnterToContinue();
                } break;
            case 0: return;
            default: errorPrintf("Ervenytelen valasztas!\n"); break;
        }

    } while (1);
}

void onExit(List* bookList, List* readerList, List* loanList) {
    closeBooksModule(bookList);
    closeReadersModule(readerList);
    closeLoanModule(loanList);
}
