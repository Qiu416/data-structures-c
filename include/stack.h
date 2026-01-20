#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Stack Stack;

Stack *stack_create(void);
void stack_destroy(Stack *s);

bool stack_is_empty(const Stack *s);
size_t stack_size(const Stack *s);

bool stack_push(Stack *s, int value);
int  stack_pop(Stack *s, bool *ok);
int  stack_peek(const Stack *s, bool *ok);

#endif
