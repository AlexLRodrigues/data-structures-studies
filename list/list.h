#ifndef LIST_H
#define LIST_H

/* =========================================================
 * Lista Duplamente Encadeada
 * Cada nó mantém referência ao anterior e ao próximo,
 * permitindo travessia e remoção em O(1) dado o nó.
 * ========================================================= */

typedef struct ListNode {
    int           data;
    struct ListNode *prev;
    struct ListNode *next;
} ListNode;

typedef struct {
    ListNode *head;
    ListNode *tail;
    int       size;
} List;

/* Aloca e retorna uma lista vazia */
List *list_create(void);

/* Insere data no início da lista — O(1) */
void list_push_front(List *list, int data);

/* Insere data no final da lista — O(1) */
void list_push_back(List *list, int data);

/* Remove e devolve o primeiro elemento em *out.
 * Retorna 0 em sucesso, -1 se a lista estiver vazia */
int list_pop_front(List *list, int *out);

/* Remove e devolve o último elemento em *out.
 * Retorna 0 em sucesso, -1 se a lista estiver vazia */
int list_pop_back(List *list, int *out);

/* Lê o elemento no índice (0-base) em *out.
 * Retorna 0 em sucesso, -1 se índice fora dos limites */
int list_get(const List *list, int index, int *out);

/* Remove a primeira ocorrência de data.
 * Retorna 0 em sucesso, -1 se não encontrado */
int list_remove_value(List *list, int data);

/* Retorna 1 se data está na lista, 0 caso contrário */
int list_contains(const List *list, int data);

/* Imprime a lista do início ao fim */
void list_print(const List *list);

/* Libera todos os nós e a estrutura da lista */
void list_free(List *list);

#endif /* LIST_H */
