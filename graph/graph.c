#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

/* ---------- helpers internos ---------- */

static int vertex_is_valid(const Graph *g, int v)
{
    return v >= 0 && v < g->num_vertices;
}

/* Fila simples baseada em array para uso interno no BFS */
typedef struct {
    int data[GRAPH_MAX_VERTICES];
    int head, tail;
} SimpleQueue;

static void sq_init(SimpleQueue *q)          { q->head = q->tail = 0; }
static int  sq_is_empty(const SimpleQueue *q) { return q->head == q->tail; }
static void sq_enqueue(SimpleQueue *q, int v) { q->data[q->tail++] = v; }
static int  sq_dequeue(SimpleQueue *q)        { return q->data[q->head++]; }

/* ---------- API pública ---------- */

Graph *graph_create(int num_vertices)
{
    if (num_vertices < 1 || num_vertices > GRAPH_MAX_VERTICES) {
        fprintf(stderr, "[graph] num_vertices deve ser entre 1 e %d\n",
                GRAPH_MAX_VERTICES);
        return NULL;
    }
    Graph *g = malloc(sizeof(Graph));
    if (!g) {
        fprintf(stderr, "[graph] falha ao alocar grafo\n");
        exit(EXIT_FAILURE);
    }
    g->num_vertices = num_vertices;
    g->num_edges    = 0;
    for (int i = 0; i < num_vertices; i++)
        g->adj[i] = NULL;
    return g;
}

int graph_add_edge(Graph *graph, int from, int to)
{
    if (!vertex_is_valid(graph, from) || !vertex_is_valid(graph, to))
        return -1;
    if (graph_has_edge(graph, from, to))
        return -1;

    AdjNode *node = malloc(sizeof(AdjNode));
    if (!node) {
        fprintf(stderr, "[graph] falha ao alocar no de adjacencia\n");
        exit(EXIT_FAILURE);
    }
    node->vertex     = to;
    node->next       = graph->adj[from];
    graph->adj[from] = node;
    graph->num_edges++;
    return 0;
}

int graph_remove_edge(Graph *graph, int from, int to)
{
    if (!vertex_is_valid(graph, from) || !vertex_is_valid(graph, to))
        return -1;

    AdjNode **cur = &graph->adj[from];
    while (*cur) {
        if ((*cur)->vertex == to) {
            AdjNode *tmp = *cur;
            *cur = tmp->next;
            free(tmp);
            graph->num_edges--;
            return 0;
        }
        cur = &(*cur)->next;
    }
    return -1;
}

int graph_has_edge(const Graph *graph, int from, int to)
{
    if (!vertex_is_valid(graph, from) || !vertex_is_valid(graph, to))
        return 0;
    for (const AdjNode *cur = graph->adj[from]; cur != NULL; cur = cur->next)
        if (cur->vertex == to) return 1;
    return 0;
}

void graph_bfs(const Graph *graph, int start)
{
    if (!vertex_is_valid(graph, start)) return;

    int visited[GRAPH_MAX_VERTICES] = {0};
    SimpleQueue q;
    sq_init(&q);

    visited[start] = 1;
    sq_enqueue(&q, start);

    printf("BFS a partir de %d: ", start);
    while (!sq_is_empty(&q)) {
        int v = sq_dequeue(&q);
        printf("%d ", v);
        for (const AdjNode *cur = graph->adj[v]; cur != NULL; cur = cur->next) {
            if (!visited[cur->vertex]) {
                visited[cur->vertex] = 1;
                sq_enqueue(&q, cur->vertex);
            }
        }
    }
    printf("\n");
}

/* DFS iterativa com pilha explícita.
 * Vértices são marcados como visitados ao serem empilhados,
 * garantindo que nenhum vértice entre na pilha mais de uma vez. */
void graph_dfs(const Graph *graph, int start)
{
    if (!vertex_is_valid(graph, start)) return;

    int visited[GRAPH_MAX_VERTICES] = {0};
    int stack[GRAPH_MAX_VERTICES];
    int top = -1;

    visited[start] = 1;
    stack[++top] = start;

    printf("DFS a partir de %d: ", start);
    while (top >= 0) {
        int v = stack[top--];
        printf("%d ", v);

        /* Coleta vizinhos e empilha em ordem reversa
         * para visitar na ordem natural da lista de adjacência */
        int neighbors[GRAPH_MAX_VERTICES], count = 0;
        for (const AdjNode *cur = graph->adj[v]; cur != NULL; cur = cur->next)
            neighbors[count++] = cur->vertex;

        for (int i = count - 1; i >= 0; i--) {
            if (!visited[neighbors[i]]) {
                visited[neighbors[i]] = 1;
                stack[++top] = neighbors[i];
            }
        }
    }
    printf("\n");
}

void graph_print(const Graph *graph)
{
    printf("Grafo (%d vertices, %d arestas):\n",
           graph->num_vertices, graph->num_edges);
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("  [%d] ->", i);
        for (const AdjNode *cur = graph->adj[i]; cur != NULL; cur = cur->next)
            printf(" %d", cur->vertex);
        printf("\n");
    }
}

void graph_free(Graph *graph)
{
    for (int i = 0; i < graph->num_vertices; i++) {
        AdjNode *cur = graph->adj[i];
        while (cur) {
            AdjNode *next = cur->next;
            free(cur);
            cur = next;
        }
    }
    free(graph);
}
