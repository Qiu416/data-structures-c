#include "stack.h"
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
  Stack *s = stack_create();
  ASSERT(s != NULL);
  ASSERT(stack_is_empty(s));
  ASSERT(stack_size(s) == 0);

  bool ok = true;
  (void) stack_pop(s, &ok);
  ASSERT(ok == false);

  ASSERT(stack_push(s, 10));
  ASSERT(stack_push(s, 20));
  ASSERT(stack_push(s, 30));
  ASSERT(stack_size(s) == 3);

  int x = stack_pop(s, &ok);
  ASSERT(ok == true && x == 30);
  x = stack_pop(s, &ok);
  ASSERT(ok == true && x == 20);
  x = stack_pop(s, &ok);
  ASSERT(ok == true && x == 10);

  ASSERT(stack_is_empty(s));
  stack_destroy(s);

  printf("test_stack: PASS\n");
  return 0;
}
