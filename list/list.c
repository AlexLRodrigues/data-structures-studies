#include <stdio.h>
#include <stdlib.h>
#include "list.h"

/* ---------- helpers internos ---------- */

static ListNode *node_create(int data)
{
    ListNode *node = malloc(sizeof(ListNode));
    if (!node) {
        fprintf(stderr, "[list] falha ao alocar no\n");
        exit(EXIT_FAILURE);
    }
    node->data = data;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

/* --------------------------------------- */

List *list_create(void)
{
    List *list = malloc(sizeof(List));
    if (!list) {
        fprintf(stderr, "[list] falha ao alocar lista\n");
        exit(EXIT_FAILURE);
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void list_push_front(List *list, int data)
{
    ListNode *node = node_create(data);
    if (list->head == NULL) {
        list->head = node;
        list->tail = node;
    } else {
        node->next       = list->head;
        list->head->prev = node;
        list->head       = node;
    }
    list->size++;
}

void list_push_back(List *list, int data)
{
    ListNode *node = node_create(data);
    if (list->tail == NULL) {
        list->head = node;
        list->tail = node;
    } else {
        node->prev       = list->tail;
        list->tail->next = node;
        list->tail       = node;
    }
    list->size++;
}

int list_pop_front(List *list, int *out)
{
    if (list->head == NULL) return -1;

    ListNode *node = list->head;
    *out = node->data;

    list->head = node->next;
    if (list->head)
        list->head->prev = NULL;
    else
        list->tail = NULL;

    free(node);
    list->size--;
    return 0;
}

int list_pop_back(List *list, int *out)
{
    if (list->tail == NULL) return -1;

    ListNode *node = list->tail;
    *out = node->data;

    list->tail = node->prev;
    if (list->tail)
        list->tail->next = NULL;
    else
        list->head = NULL;

    free(node);
    list->size--;
    return 0;
}

int list_get(const List *list, int index, int *out)
{
    if (index < 0 || index >= list->size) return -1;

    /* Percorre pelo lado mais próximo para minimizar iterações */
    ListNode *cur;
    if (index <= list->size / 2) {
        cur = list->head;
        for (int i = 0; i < index; i++)
            cur = cur->next;
    } else {
        cur = list->tail;
        for (int i = list->size - 1; i > index; i--)
            cur = cur->prev;
    }
    *out = cur->data;
    return 0;
}

int list_remove_value(List *list, int data)
{
    for (ListNode *cur = list->head; cur != NULL; cur = cur->next) {
        if (cur->data != data) continue;

        if (cur->prev) cur->prev->next = cur->next;
        else           list->head      = cur->next;

        if (cur->next) cur->next->prev = cur->prev;
        else           list->tail      = cur->prev;

        free(cur);
        list->size--;
        return 0;
    }
    return -1;
}

int list_contains(const List *list, int data)
{
    for (const ListNode *cur = list->head; cur != NULL; cur = cur->next)
        if (cur->data == data) return 1;
    return 0;
}

void list_print(const List *list)
{
    printf("Lista (%d elementos): NULL", list->size);
    for (const ListNode *cur = list->head; cur != NULL; cur = cur->next)
        printf(" <-> [%d]", cur->data);
    printf(" <-> NULL\n");
}

void list_free(List *list)
{
    ListNode *cur = list->head;
    while (cur) {
        ListNode *next = cur->next;
        free(cur);
        cur = next;
    }
    free(list);
}
