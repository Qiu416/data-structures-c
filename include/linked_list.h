#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef struct LinkedList LinkedList;

LinkedList *ll_create(void);
void ll_destroy(LinkedList *list);

bool ll_is_empty(const LinkedList *list);
size_t ll_size(const LinkedList *list);

bool ll_push_front(LinkedList *list, int value);
bool ll_push_back(LinkedList *list, int value);

int ll_pop_front(LinkedList *list, bool *ok);
int ll_pop_back(LinkedList *list, bool *ok);

#endif