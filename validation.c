#include "validation.h"

void trim(char* s) {
    if (!s) return;

    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1]))
        s[--len] = '\0';

    const char* start = s;
    while (*start && isspace((unsigned char)*start))
        start++;

    if (start != s)
        memmove(s, start, strlen(start) + 1);
}

bool validateISBN(const char* isbn) {
    const size_t len = strlen(isbn);
    if (len != 10)
        return false;

    for (int i = 0; i < 9; i++)
        if (!isdigit((unsigned char)isbn[i]))
            return false;

    const char last = isbn[9];
    if (!(isdigit((unsigned char)last) || last == 'X' || last == 'x'))
        return false;

    int sum = 0;

    for (int i = 0; i < 9; i++)
        sum += (isbn[i] - '0') * (10 - i);

    const int checkVal = (last == 'X' || last == 'x') ? 10 : (last - '0');
    sum += checkVal;

    return (sum % 11) == 0;
}

bool validateDate(const char* s) {
    if (strlen(s) != 10) return false;
    if (s[4] != '.' || s[7] != '.') return false;

    char* end;
    const long y = strtol(s , &end, 10);
    if (end != s + 4) return false;
    if (y > 9999) return false;

    const long m = strtol(s + 5, &end, 10);
    if (end != s + 7) return false;

    const long d = strtol(s + 8, &end, 10);
    if (end != s + 10) return false;

    if (m < 1 || m > 12) return false;

    static const int months[12] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };

    const int maxDays = months[m-1];

    if (d < 1 || d > maxDays) return false;

    return true;
}
bool validateEmail(const char* email) {
    const char* at = strchr(email, '@');
    if (!at) return false;

    const char* dot = strchr(at + 1, '.');
    if (!dot) return false;

    if (at == email || dot[1] == '\0') return false;

    return true;
}

bool validateUniqueISBN(const List* bookList, const char* isbn) {
    const Node* current = bookList->head;
    while (current) {
        if (strcmp(((Book*)current->data)->isbn, isbn) == 0) return false;
        current = current->next;
    }
    return true;
}

bool validateUniqueEmail(const List* readerList, const char* email) {
    const Node* current = readerList->head;
    while (current) {
        if (strcmp(((Reader*)current->data)->email, email) == 0) return false;
        current = current->next;
    }
    return true;
}