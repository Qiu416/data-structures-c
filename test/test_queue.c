#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ASSERT(cond) do { \
  if (!(cond)) { \
    fprintf(stderr, "ASSERT failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
    exit(1); \
  } \
} while (0)

int main(void) {
  Queue *q = queue_create();
  ASSERT(q != NULL);

  ASSERT(queue_is_empty(q));
  ASSERT(queue_size(q) == 0);

  bool ok = true;
  (void) queue_dequeue(q, &ok);
  ASSERT(ok == false);

  ASSERT(queue_enqueue(q, 1));
  ASSERT(queue_enqueue(q, 2));
  ASSERT(queue_enqueue(q, 3));
  ASSERT(queue_size(q) == 3);

  int x = queue_peek(q, &ok);
  ASSERT(ok == true && x == 1);
  ASSERT(queue_size(q) == 3);

  x = queue_dequeue(q, &ok);
  ASSERT(ok == true && x == 1);
  x = queue_dequeue(q, &ok);
  ASSERT(ok == true && x == 2);
  x = queue_dequeue(q, &ok);
  ASSERT(ok == true && x == 3);

  ASSERT(queue_is_empty(q));
  queue_destroy(q);

  printf("test_queue: PASS\n");
  return 0;
}
