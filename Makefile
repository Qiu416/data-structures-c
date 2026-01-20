CC=clang
CFLAGS=-std=c11 -Wall -Wextra -Werror -Iinclude

all: test_linked_list test_stack test_queue

test_linked_list: src/linked_list.c test/test_linked_list.c
	$(CC) $(CFLAGS) src/linked_list.c test/test_linked_list.c -o test_linked_list

test_stack: src/linked_list.c src/stack.c test/test_stack.c
	$(CC) $(CFLAGS) src/linked_list.c src/stack.c test/test_stack.c -o test_stack

test_queue: src/linked_list.c src/queue.c test/test_queue.c
	$(CC) $(CFLAGS) src/linked_list.c src/queue.c test/test_queue.c -o test_queue

test: all
	./test_linked_list
	./test_stack
	./test_queue

clean:
	rm -f test_linked_list test_stack test_queue
