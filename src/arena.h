#ifndef ARENA_H
#define ARENA_H
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct{
	//valor que queremos alocar
	void *base;
	//tamanho da arena
	size_t size;
	//posição atual da alocação
	size_t offset;
	//quantidade de memoria usada
	size_t commited;
} Arena;

//O allocator para gerenciar nossa Arena
//isso explodiu minha mente
typedef struct {
	//um ponteiro para uma função alloc com parametros size e context, ou seja implementaremos uma função com esses parametros e armazenaremos na struct
    void *(*alloc)(size_t size, void *context);
	//um ponteiro para uma função free com parametros size, ptr e context; ou seja implementaremos uma função com esses parametros e armazenaremos na struct
    void (*free)(size_t size, void *ptr, void *context);
	//ponteiro genérico que nos permite passar informações para as duas funções acima
    void *context;
} Allocator;

//DEFINES

//T = tipo | n = qtd de elementos | a = Allocator  || Macro para uma função que aloca memória
#define make(T, n, a) ((T *) ((a).alloc(sizeof(T) * n, (a).context)))
// s = tamanho | p = ponteiro | a = Allocator || Macro para uma função que libera memória
#define release(s,p,a) ((a).free(s,p, (a).context))

#define DEFAULT_ALIGNMENT (2 * sizeof(void *))

//isso é um compound literal, tipo um construtor em uma linguagem POO, ele apenas inicializa o Allocator diretamente
#define arena_alloc_init(a) (Allocator){arena_alloc,arena_free, a}

//temos aqui um macro para vericar se um número é potencia de dois, usando bit shift com o operador AND para comparar os binários já que toda potencia de dois possúi 1 em sua composição e potencia de dois é útil para calcular memória
#define is_power_of_two(x) ((x != 0) && ((x & ( x - 1)) == 0 ))

//PROTOTYPES
uintptr_t align_forward(uintptr_t ptr, size_t alignment);

void *arena_alloc_aligned(Arena *a, size_t size, size_t alignment);

void *arena_alloc(size_t size, void *context);

void arena_free_all(void *context);

Arena arena_init(void *buffer, size_t size);

void arena_debug_print(Arena *arena);

int realloc_arena(Arena *arena);


#ifdef ARENA_IMPLEMENTATION

//Recebe um valor de endereço de memória e ajusta esse endereço para que ele fique alinhado a determindado valor. quero morrer 
uintptr_t align_forward(uintptr_t ptr, size_t alignment){
	//p = endereço que será ajustado | a = alinhamento desejado | modulo = quanto o endereço está desalinhado
	uintptr_t p,a, modulo;
	if(!is_power_of_two(alignment))
		return 0;
	

	p = ptr;
	a = (uintptr_t) alignment;
	//calculamos o resto da divisão do endereço pelo alinhamento
	//mesma coisa de fazer: modulo = p % a;
	modulo = p & (a - 1);

	//se o modulo for diferente de zero, precisamos avançar o endereço até o próximo alignment que for múltiplo de dois
	if(modulo)
		p += a - modulo;


	return p;
}

//aloca a arena na memória de forma alinhada para que os valores fiquem próximos uns dos outros
void *arena_alloc_aligned(Arena *a, size_t size, size_t alignment){
	//calcula a posição atual do endereço de memória, estamos descobrindo onde a próxima alocação começaria.
	uintptr_t curr_ptr = (uintptr_t) a->base + (uintptr_t) a->offset;
	//alinha o endereço para o próximo endereço multiplo de dois e usa o alinhamento solicitado
	uintptr_t offset = align_forward(curr_ptr, alignment);
	//offset representa uma posição relativa ao começo do bloco de memória da arena
	offset -= (uintptr_t)a->base;

	//Verifica se existe espaço suficiente
	if(offset + size > a->size)
		return 0;

	//atualizando a memória alocada
	a->commited += size;
	//obtendo o ponteiro da alocação
	void *ptr = (uint8_t *) a->base + offset;
   	a->offset = offset + size;

	return ptr;
}

//estou tão cansado, queria dormir o dia todo, o tempo todo
//para não ter que lembrar quem sou eu
//Aloca a arena usando o alloc_aligned
void *arena_alloc(size_t size, void *context){
	if(!size)
		return 0;

	return arena_alloc_aligned((Arena *) context, size, DEFAULT_ALIGNMENT);
}

//Não faz nada (igual eu)
void arena_free(size_t size, void *ptr, void *context){
	(void)ptr; (void)size; (void) context;
}

//libera o espaço de memoria da arena inteira
void arena_free_all(void *context){
	Arena *a = context;
	//offset colocado em zero para reutilizarmos o espaço já previamente alocado para colocar novas variáveis
	a->offset = 0;
	//commited em zero para "zerarmos" o tanto de memória usada
	a->commited = 0;
}

//inicializa a arena
Arena arena_init(void *buffer, size_t size) {
	return (Arena){.base = buffer, .size = size};
}

//imprime na tela informações sobre arena, é útil para debug somente não usar em produção
void arena_debug_print(Arena *arena){
	size_t bar_width = 40;

	printf("\n============= ARENA DEBUG ==============\n\n");

	printf("Capacity:	%zu Bytes\n", arena->size);
	printf("Used:		%zu Bytes\n", arena->offset);
	printf("Free:		%zu Bytes\n", arena->size - arena->offset);

	printf("\n[");

    for (size_t i = 0; i < bar_width; i++) {
        if (i < (arena->offset * bar_width) / arena->size)
            printf("#");
        else
            printf(".");
    }

    printf("]\n\n");

}

//função para realocar a arena, poderia ser melhor btw
int realloc_arena(Arena *arena){
	size_t size = arena->size * 2;
	void *new_buffer = malloc(size);
			
	if(new_buffer == NULL)
		return 1;

	memcpy(new_buffer, arena->base, arena->offset);

	free(arena->base);

	arena->base = new_buffer;
	arena->size = size;

	return 0;
}


#endif
#endif
