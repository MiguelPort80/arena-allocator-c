#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>


typedef struct{
	//valor que queremos alocar
	void *base;
	//tamanho da arena
	size_t size;
	//quantidade de memoria usada
	size_t offset;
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

//T = tipo | n = qtd de elementos | a = Allocator
#define make(T, n, a) ((T *) ((a).alloc(sizeof(T) * n, (a).context)))
// s = tamanho | p = ponteiro | a = Allocator
#define release(s,p,a) ((a).free(s,p, (a).context))

#define DEFAULT_ALIGNMENT (2 * sizeof(void *))

//isso é um compound literal, tipo um construtor em uma linguagem POO, ele apenas inicializa o Allocator diretamente
#define arena_alloc_init(a) (Allocator){arena_alloc,arena_free, a}

//temos aqui um macro para vericar se um número é potencia de dois, usando bit shift com o operador AND para comparar os binários já que toda potencia de dois possúi 1 em sua composição
#define is_power_of_two(x) ((x != 0) && ((x & ( x - 1)) == 0 ))


int main(void){
	

	return 0;
}
