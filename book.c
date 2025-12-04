#include "book.h"

Book* createBook(
    const char* isbn,
    const char* title,
    const char* author,
    const char* genre,
    const char* release,
    const int amount,
    const int available) {

    Book* b = malloc(sizeof(Book));
    if (!b) return NULL;

    b->isbn = strdup(isbn);
    b->title = strdup(title);
    b->author = strdup(author);
    b->genre = strdup(genre);
    b->release_date = strdup(release);
    b->amount = amount;
    b->available = available;

    return b;

}

void freeBook(void* data) {
    Book* b = data;
    free(b->isbn);
    free(b->title);
    free(b->author);
    free(b->genre);
    free(b->release_date);
    free(b);
}