#include "queue.h"
#include "linked_list.h"
#include <stdlib.h>

struct Queue {
  LinkedList *list;
};

Queue *queue_create(void) {
  Queue *q = malloc(sizeof(*q));
  if (!q) return NULL;
  q->list = ll_create();
  if (!q->list) {
    free(q);
    return NULL;
  }
  return q;
}

void queue_destroy(Queue *q) {
  if (!q) return;
  ll_destroy(q->list);
  free(q);
}

bool queue_is_empty(const Queue *q) {
  return !q || ll_is_empty(q->list);
}

size_t queue_size(const Queue *q) {
  return q ? ll_size(q->list) : 0;
}

bool queue_enqueue(Queue *q, int value) {
  if (!q) return false;
  return ll_push_back(q->list, value);
}

int queue_dequeue(Queue *q, bool *ok) {
  if (!q) {
    if (ok) *ok = false;
    return 0;
  }
  return ll_pop_front(q->list, ok);
}

int queue_peek(const Queue *q, bool *ok) {
  if (!q) {
    if (ok) *ok = false;
    return 0;
  }
  // 先用 pop+push 临时 peek（如果你还没加 ll_front）
  if (ll_is_empty(q->list)) {
    if (ok) *ok = false;
    return 0;
  }
  bool tmp_ok = false;
  int v = ll_pop_front(q->list, &tmp_ok);
  ll_push_front(q->list, v);
  if (ok) *ok = true;
  return v;
}
