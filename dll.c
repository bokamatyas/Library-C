#include "common.h"
#include "dll.h"

List* listCreate(void (*free_fn)(void*)) {
    List* list = malloc(sizeof(List));
    if (!list) return NULL;
    list->head = list->tail = NULL;
    list->size = 0;
    list->free_fn = free_fn;
    return list;
}

void listDestroy(List* list) {
    if (!list) return;
    Node* current = list->head;
    while (current) {
        Node* next = current->next;
        if (list->free_fn) list->free_fn(current->data);
        free(current);
        current = next;
    }
    free(list);
}

void listAppend(List* list, void* data) {
    if (!list) return;
    Node* node = malloc(sizeof(Node));
    node->data = data;
    node->prev = list->tail;
    node->next = NULL;

    if (list->tail)
        list->tail->next = node;
    else
        list->head = node;

    list->tail = node;
    list->size++;
}

void listRemove(List* list, Node* node) {
    if (!list || !node) return;

    if (node->prev)
        node->prev->next = node->next;
    else
        list->head = node->next;

    if (node->next)
        node->next->prev = node->prev;
    else
        list->tail = node->prev;

    if (list->free_fn)
        list->free_fn(node->data);
    free(node);
    list->size--;
}
