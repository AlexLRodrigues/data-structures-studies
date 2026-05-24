#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

Queue *queue_create(void)
{
    Queue *queue = malloc(sizeof(Queue));
    if (!queue) {
        fprintf(stderr, "[queue] falha ao alocar fila\n");
        exit(EXIT_FAILURE);
    }
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;
    return queue;
}

void queue_enqueue(Queue *queue, int data)
{
    QueueNode *node = malloc(sizeof(QueueNode));
    if (!node) {
        fprintf(stderr, "[queue] falha ao alocar no\n");
        exit(EXIT_FAILURE);
    }
    node->data = data;
    node->next = NULL;

    if (queue->tail == NULL) {
        queue->head = node;
        queue->tail = node;
    } else {
        queue->tail->next = node;
        queue->tail       = node;
    }
    queue->size++;
}

int queue_dequeue(Queue *queue, int *out)
{
    if (queue->head == NULL) return -1;

    QueueNode *node = queue->head;
    *out        = node->data;
    queue->head = node->next;

    if (queue->head == NULL)
        queue->tail = NULL;

    free(node);
    queue->size--;
    return 0;
}

int queue_peek_front(const Queue *queue, int *out)
{
    if (queue->head == NULL) return -1;
    *out = queue->head->data;
    return 0;
}

int queue_is_empty(const Queue *queue)
{
    return queue->head == NULL;
}

int queue_size(const Queue *queue)
{
    return queue->size;
}

void queue_print(const Queue *queue)
{
    printf("Fila (%d elementos) — frente -> fundo:\n  ", queue->size);
    for (const QueueNode *cur = queue->head; cur != NULL; cur = cur->next) {
        printf("[%d]", cur->data);
        if (cur->next) printf(" -> ");
    }
    printf("\n");
}

void queue_free(Queue *queue)
{
    QueueNode *cur = queue->head;
    while (cur) {
        QueueNode *next = cur->next;
        free(cur);
        cur = next;
    }
    free(queue);
}
