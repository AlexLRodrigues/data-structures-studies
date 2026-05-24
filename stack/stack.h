#ifndef STACK_H
#define STACK_H

/* =========================================================
 * Pilha Encadeada (LIFO — Last In, First Out)
 * O topo é sempre o nó mais recentemente inserido.
 * Todas as operações principais são O(1).
 * ========================================================= */

typedef struct StackNode {
    int              data;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    int        size;
} Stack;

/* Aloca e retorna uma pilha vazia */
Stack *stack_create(void);

/* Empilha data no topo — O(1) */
void stack_push(Stack *stack, int data);

/* Desempilha o topo em *out.
 * Retorna 0 em sucesso, -1 se a pilha estiver vazia */
int stack_pop(Stack *stack, int *out);

/* Lê o topo em *out sem remover.
 * Retorna 0 em sucesso, -1 se a pilha estiver vazia */
int stack_peek(const Stack *stack, int *out);

/* Retorna 1 se a pilha está vazia, 0 caso contrário */
int stack_is_empty(const Stack *stack);

/* Retorna o número de elementos na pilha */
int stack_size(const Stack *stack);

/* Imprime a pilha do topo à base */
void stack_print(const Stack *stack);

/* Libera todos os nós e a estrutura da pilha */
void stack_free(Stack *stack);

#endif /* STACK_H */
