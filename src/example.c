#include <stdio.h>
#include <stdlib.h>

#define ARENA_IMPLEMENTATION
#include "arena.h"



int main(void){
	size_t size = 1024 * 2;
	void *buffer = malloc(size);
	Arena arena = arena_init(buffer, size);
	Allocator allocator = arena_alloc_init(&arena);

	int *x = make(int,420, allocator); 
	size_t *y = make(size_t, 23, allocator);
	char *z = make(char, 69, allocator);


	for (int i = 0; i < 420; i += 1) x[i] = i;
	for (int i = 0; i < 23; i += 1)  y[i] = (size_t)i;
	for (int i = 0; i < 69; i += 1)  z[i] = (char)i + '!';

	arena_debug_print(&arena);
	realloc_arena(&arena);

	int *w = make(int, 200, allocator);
	for (int i = 0; i < 200; i += 1) w[i] = i;

	arena_debug_print(&arena);
	arena_free_all(&arena);
	buffer = arena.base;
	release(arena.size,buffer,allocator); 
	free(buffer);

	return 0;

	return 0;
}
