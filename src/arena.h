#ifndef ARENA_H

#define ARENA_H
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>


typedef struct{
	//aponta para o bloco de memória reservado.
	unsigned char *memory; 
	//tamanho do bloco em bytes
	size_t capacity;
	//guarda quantos bytes foram usados
	size_t offset; 
}Arena;

int arena_init(Arena *arena, size_t capacity);
void *arena_alloc(Arena *arena, size_t size, size_t alignment);
void arena_reset(Arena *arena);
void arena_destroy(Arena *arena);

#ifdef ARENA_IMPLEMENTATION
//inicia a arena
int arena_init(Arena *arena, size_t capacity){
	if(arena == NULL || capacity == 0){
		return 0;
	}

	arena->memory = malloc(capacity);
	if(arena->memory == NULL){
		arena->capacity = 0;
		arena->offset = 0;
		return 0;
	}

	arena->capacity = capacity;
	arena->offset = 0;
	return 1;
}

//aloca a arena
void *arena_alloc(Arena *arena, size_t size, size_t alignment){
	if(arena == NULL || size == 0 || alignment == 0 || arena->memory == NULL){
		return NULL;
	}
	//verifica se o alinhamento é potencia de dois, se não for retorna nulo
	if((alignment & (alignment - 1)) != 0){
		return NULL;
	}
	//converte o endereço atual em int
	uintptr_t base = (uintptr_t) arena->memory;
	//calcula o endereço onde começa a proxima alocação
	uintptr_t current = base + arena->offset;
	//calcula quanto o endereço excede o alinhamento
	uintptr_t remainder = current & (alignment - 1);
	//calcula os bytes necessários para alinhar 
	size_t padding = remainder ? alignment - remainder : 0; 

	//verifica se cabe o preencimento 
	if(padding > arena->capacity - arena->offset){
		return NULL;
	}
	//calcula o alinhamento da alocação lkakaskad
	size_t start = arena->offset + padding;

	if (size > arena->capacity - start) {          // Verifica se o pedido cabe no espaço restante.
        return NULL;                               // Falha se a arena não tiver espaço suficiente.
    }
	//guarda o endereço de memória alocada
	void *result = arena->memory + start;
	//avança o deslocamento após alocação
	arena->offset = start + size;
	//devolve o endereço do bloco alocado
	return result;
}

//reutiliza a arena descartando suas alocações(obs: isso não libera o bloco de memória utilizado)
void arena_reset(Arena *arena){
	if(arena != NULL){
		//faz a proxima alocação começar no inicio
		arena->offset = 0;
	}
}

//libera o bloco de memória usado pela arena
void arena_destroy(Arena *arena){
	if(arena != NULL){
		free(arena->memory);
		arena->memory = NULL;
		arena->capacity = 0;
		arena->offset = 0;
	}

}

#endif
#endif
