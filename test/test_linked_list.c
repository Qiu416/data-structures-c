#include "linked_list.h"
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
  LinkedList *list = ll_create();
  ASSERT(list != NULL);

  ASSERT(ll_is_empty(list));
  ASSERT(ll_size(list) == 0);

  bool ok = true;
  (void) ll_pop_front(list, &ok);
  ASSERT(ok == false);

  ASSERT(ll_push_front(list, 10));
  ASSERT(ll_push_front(list, 20));
  ASSERT(ll_size(list) == 2);

  int x = ll_pop_front(list, &ok);
  ASSERT(ok == true && x == 20);
  x = ll_pop_front(list, &ok);
  ASSERT(ok == true && x == 10);
  ASSERT(ll_is_empty(list));

  ASSERT(ll_push_back(list, 1));
  ASSERT(ll_push_back(list, 2));
  ASSERT(ll_size(list) == 2);

  int y = ll_pop_front(list, &ok);
  ASSERT(ok == true && y == 1);
  y = ll_pop_front(list, &ok);
  ASSERT(ok == true && y == 2);
  ASSERT(ll_is_empty(list));

  ll_destroy(list);
  printf("test_linked_list: PASS\n");
  return 0;
}