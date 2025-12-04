#include "io.h"

void readBooksFromFile(List* bookList) {
    FILE *fptr = fopen("./books.csv", "r");

    if (!fptr)
        return;

    char line[1024];
    while (fgets(line, sizeof(line), fptr)) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) == 0) continue;

        const char *isbn = NULL;
        const char *title = NULL;
        const char *author  = NULL;
        const char *genre  = NULL;
        const char *release  = NULL;
        int amount = 1, available = 1;

        const char *token = strtok(line, ";");
        if (token)
            isbn = token;
        token = strtok(NULL, ";");
        if (token)
            title = token;
        token = strtok(NULL, ";");
        if (token)
            author = token;
        token = strtok(NULL, ";");
        if (token)
            genre = token;
        token = strtok(NULL, ";");
        if (token)
            release =token;
        token = strtok(NULL, ";");
        if (token)
            amount = toInt(token);
        token = strtok(NULL, ";");
        if (token)
            available = toInt(token);
        listAppend(
            bookList,
            createBook(
                isbn,
                title,
                author,
                genre,
                release,
                amount,
                available
            )
        );
    }
    fclose(fptr);
}

void writeBooksIntoFile(const List* bookList) {
    FILE *fptr = fopen("./books.csv", "w");
    const Node* current = bookList->head;
    if (!fptr)
        return;

    while (current) {
        fprintf(fptr, "%s;", ((Book*)current->data)->isbn);
        fprintf(fptr, "%s;", ((Book*)current->data)->title);
        fprintf(fptr, "%s;", ((Book*)current->data)->author);
        fprintf(fptr, "%s;", ((Book*)current->data)->genre);
        fprintf(fptr, "%s;", ((Book*)current->data)->release_date);
        fprintf(fptr, "%d;", ((Book*)current->data)->amount);
        fprintf(fptr, "%d;", ((Book*)current->data)->available);
        fprintf(fptr, "\n");
        current = current->next;
    }
    fclose(fptr);
}

void readReadersFromFile(List* readerList) {
    FILE *fptr = fopen("./readers.csv", "r");
    char line[1024];

    if (!fptr)
        return;

    while (fgets(line, sizeof(line), fptr)) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) == 0)
            continue;

        const char *name = NULL;
        const char *email = NULL;
        bool hasActiveLoan = false;

        const char *token = strtok(line, ";");
        if (token)
            name = token;
        token = strtok(NULL, ";");
        if (token)
            email = token;
        token = strtok(NULL, ";");
        if (token && strcmp(token, "true") == 0)
            hasActiveLoan = true;

        listAppend(
            readerList,
            createReader(
                name,
                email,
                hasActiveLoan
            )
        );
    }
    fclose(fptr);
}

void writeReadersIntoFile(const List* readerList) {
    FILE *fptr = fopen("./readers.csv", "w");
    const Node* current = readerList->head;

    if (!fptr)
        return;

    while (current) {
        fprintf(fptr, "%s;", ((Reader*)current->data)->name);
        fprintf(fptr, "%s;", ((Reader*)current->data)->email);
        fprintf(fptr, "%s;", ((Reader*)current->data)->has_active_loan ? "true": "false");
        fprintf(fptr, "\n");
        current = current->next;
    }
    fclose(fptr);
}

void readLoansFromFile(List* loanList) {
    FILE *fptr = fopen("./loans.csv", "r");
    char line[126];

    if (!fptr)
        return;

    while (fgets(line, sizeof(line), fptr)) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) == 0) continue;

        const char *isbn = NULL;
        const char *email = NULL;
        time_t startTime = time(NULL), endTime = startTime + 30 * 24 * 60 * 60;

        const char *token = strtok(line, ";");
        if (token)
            isbn = token;
        token = strtok(NULL, ";");
        if (token)
            email = token;
        token = strtok(NULL, ";");
        if (token)
            startTime = (time_t)toInt(token);
        token = strtok(NULL, ";");
        if (token)
            endTime = (time_t)toInt(token);

        listAppend(
            loanList,
            createLoan(
                isbn,
                email,
                startTime,
                endTime
            )
        );
    }
    fclose(fptr);
}

void writeLoansIntoFile(const List* loanList) {
    FILE *fptr = fopen("./loans.csv", "w");
    const Node* current = loanList->head;

    if (!fptr)
        return;

    while (current) {
        fprintf(fptr, "%s;", ((Loan*)current->data)->isbn);
        fprintf(fptr, "%s;", ((Loan*)current->data)->email);
        fprintf(fptr, "%lld;", ((Loan*)current->data)->startTime);
        fprintf(fptr, "%lld;", ((Loan*)current->data)->endTime);

        fprintf(fptr, "\n");
        current = current->next;
    }
    fclose(fptr);
}