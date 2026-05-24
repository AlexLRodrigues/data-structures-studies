#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

Stack *stack_create(void)
{
    Stack *stack = malloc(sizeof(Stack));
    if (!stack) {
        fprintf(stderr, "[stack] falha ao alocar pilha\n");
        exit(EXIT_FAILURE);
    }
    stack->top  = NULL;
    stack->size = 0;
    return stack;
}

void stack_push(Stack *stack, int data)
{
    StackNode *node = malloc(sizeof(StackNode));
    if (!node) {
        fprintf(stderr, "[stack] falha ao alocar no\n");
        exit(EXIT_FAILURE);
    }
    node->data  = data;
    node->next  = stack->top;
    stack->top  = node;
    stack->size++;
}

int stack_pop(Stack *stack, int *out)
{
    if (stack->top == NULL) return -1;

    StackNode *node = stack->top;
    *out        = node->data;
    stack->top  = node->next;
    free(node);
    stack->size--;
    return 0;
}

int stack_peek(const Stack *stack, int *out)
{
    if (stack->top == NULL) return -1;
    *out = stack->top->data;
    return 0;
}

int stack_is_empty(const Stack *stack)
{
    return stack->top == NULL;
}

int stack_size(const Stack *stack)
{
    return stack->size;
}

void stack_print(const Stack *stack)
{
    printf("Pilha (%d elementos) — topo:\n", stack->size);
    for (const StackNode *cur = stack->top; cur != NULL; cur = cur->next)
        printf("  [ %d ]\n", cur->data);
    printf("  ------- base\n");
}

void stack_free(Stack *stack)
{
    StackNode *cur = stack->top;
    while (cur) {
        StackNode *next = cur->next;
        free(cur);
        cur = next;
    }
    free(stack);
}
