#ifndef BOOK_H
#define BOOK_H

#include <stdbool.h>
#include "common.h"

typedef struct Book {
    char *isbn;
    char *title;
    char *author;
    char *genre;
    char *release_date;
    int amount;
    int available;
} Book;

Book* createBook(
    const char* isbn,
    const char* title,
    const char* author,
    const char* genre,
    const char* release,
    int amount,
    int available
);

void freeBook(void* data);

#endif
