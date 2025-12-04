#ifndef DLL_H
#define DLL_H

#include "debugmalloc.h"

typedef struct Node {
    void* data;
    struct Node* prev;
    struct Node* next;
} Node;

typedef struct List {
    Node* head;
    Node* tail;
    size_t size;

    void (*free_fn)(void*);
} List;

List* listCreate(void (*free_fn)(void*));
void listDestroy(List* list);
void listAppend(List* list, void* data);
void listRemove(List* list, Node* node);

#endif //DLL_H