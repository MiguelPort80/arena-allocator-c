#include <stdio.h>
#define ARENA_IMPLEMENTATION
#include "arena.h"

int main(void)
{
    Arena arena;

    if (!arena_init(&arena, 1024 * 1024)) {
        return 1;
    }

    int *numbers = arena_alloc(&arena, 100 * sizeof *numbers, _Alignof(int));
    if (numbers == NULL) {
        arena_destroy(&arena);
        return 1;
    }

    for (int i = 0; i < 100; ++i) {
        numbers[i] = i;
    }

    printf("%d\n", numbers[42]);

    arena_reset(&arena);   /* Descarta todas as alocações de uma vez. */
    arena_destroy(&arena);
    return 0;
}

