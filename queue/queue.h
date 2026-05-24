#ifndef QUEUE_H
#define QUEUE_H

/* =========================================================
 * Fila Encadeada (FIFO — First In, First Out)
 * Enfileira pelo tail e desenfileira pelo head.
 * Todas as operações principais são O(1).
 * ========================================================= */

typedef struct QueueNode {
    int               data;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *head;   /* frente da fila — próximo a sair  */
    QueueNode *tail;   /* fundo da fila  — último inserido */
    int        size;
} Queue;

/* Aloca e retorna uma fila vazia */
Queue *queue_create(void);

/* Enfileira data no fundo — O(1) */
void queue_enqueue(Queue *queue, int data);

/* Desenfileira o elemento da frente em *out.
 * Retorna 0 em sucesso, -1 se a fila estiver vazia */
int queue_dequeue(Queue *queue, int *out);

/* Lê o elemento da frente em *out sem remover.
 * Retorna 0 em sucesso, -1 se a fila estiver vazia */
int queue_peek_front(const Queue *queue, int *out);

/* Retorna 1 se a fila está vazia, 0 caso contrário */
int queue_is_empty(const Queue *queue);

/* Retorna o número de elementos na fila */
int queue_size(const Queue *queue);

/* Imprime a fila da frente ao fundo */
void queue_print(const Queue *queue);

/* Libera todos os nós e a estrutura da fila */
void queue_free(Queue *queue);

#endif /* QUEUE_H */
