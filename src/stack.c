#include "stack.h"
#include "linked_list.h"
#include <stdlib.h>

struct Stack {
  LinkedList *list;
};

Stack *stack_create(void) {
  Stack *s = malloc(sizeof(*s));
  if (!s) return NULL;

  s->list = ll_create();
  if (!s->list) {
    free(s);
    return NULL;
  }
  return s;
}

void stack_destroy(Stack *s) {
  if (!s) return;
  ll_destroy(s->list);
  free(s);
}

bool stack_is_empty(const Stack *s) {
  return !s || ll_is_empty(s->list);
}

size_t stack_size(const Stack *s) {
  return s ? ll_size(s->list) : 0;
}

bool stack_push(Stack *s, int value) {
  if (!s) return false;
  return ll_push_front(s->list, value);
}

int stack_pop(Stack *s, bool *ok) {
  if (!s) {
    if (ok) *ok = false;
    return 0;
  }
  return ll_pop_front(s->list, ok);
}

int stack_peek(const Stack *s, bool *ok) {
  if (!s) {
    if (ok) *ok = false;
    return 0;
  }
  // 如果你还没加 ll_front，就先用 pop+push 临时实现也行
  // 建议你后面加 ll_front，然后这里改成 return ll_front(s->list, ok);
  if (ll_is_empty(s->list)) {
    if (ok) *ok = false;
    return 0;
  }

  // 临时：取出再塞回去（值不变，但会动一下结构）
  bool tmp_ok = false;
  int val = ll_pop_front(s->list, &tmp_ok);
  ll_push_front(s->list, val);

  if (ok) *ok = true;
  return val;
}
