#include "linked_list.h"
#include <stdlib.h>

typedef struct Node {
  int value;
  struct Node *next;
} Node;

struct LinkedList {
  Node *head;
  Node *tail;
  size_t size;
};

LinkedList *ll_create(void) {
  LinkedList *list = malloc(sizeof(*list));
  if (!list) return NULL;
  list->head = NULL;
  list->tail = NULL;
  list->size = 0;
  return list;
}

void ll_destroy(LinkedList *list) {
  if (!list) return;
  Node *cur = list->head;
  while (cur) {
    Node *next = cur->next;
    free(cur);
    cur = next;
  }
  free(list);
}

bool ll_is_empty(const LinkedList *list) {
  return !list || list->size == 0;
}

size_t ll_size(const LinkedList *list) {
  return list ? list->size : 0;
}

bool ll_push_front(LinkedList *list, int value) {
  if (!list) return false;

  Node *n = malloc(sizeof(*n));
  if (!n) return false;

  n->value = value;
  n->next = list->head;
  list->head = n;

  if (list->tail == NULL) {
    // was empty
    list->tail = n;
  }

  list->size++;
  return true;
}

bool ll_push_back(LinkedList *list, int value) {
  if (!list) return false;

  Node *n = malloc(sizeof(*n));
  if (!n) return false;

  n->value = value;
  n->next = NULL;

  if (list->tail == NULL) {
    // empty list
    list->head = n;
    list->tail = n;
  } else {
    list->tail->next = n;
    list->tail = n;
  }

  list->size++;
  return true;
}

int ll_pop_front(LinkedList *list, bool *ok) {
  if (!list || list->head == NULL) {
    if (ok) *ok = false;
    return 0;
  }

  Node *old = list->head;
  int val = old->value;

  list->head = old->next;
  if (list->head == NULL) {
    // became empty
    list->tail = NULL;
  }

  free(old);
  list->size--;

  if (ok) *ok = true;
  return val;
}

int ll_pop_back(LinkedList *list, bool *ok) {
  if (!list || list->head == NULL) {
    if (ok) *ok = false;
    return 0;
  }

  // one element
  if (list->head == list->tail) {
    int val = list->head->value;
    free(list->head);
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    if (ok) *ok = true;
    return val;
  }

  // find node before tail
  Node *cur = list->head;
  while (cur->next != list->tail) {
    cur = cur->next;
  }

  int val = list->tail->value;
  free(list->tail);
  cur->next = NULL;
  list->tail = cur;
  list->size--;

  if (ok) *ok = true;
  return val;
}
