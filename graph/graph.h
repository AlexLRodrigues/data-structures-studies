#ifndef GRAPH_H
#define GRAPH_H

/* =========================================================
 * Grafo Dirigido com Lista de Adjacência
 * Representação: array de listas encadeadas de vizinhos.
 * add_edge / has_edge: O(grau do vértice)
 * BFS / DFS: O(V + E)
 * ========================================================= */

#define GRAPH_MAX_VERTICES 64

typedef struct AdjNode {
    int              vertex;
    struct AdjNode  *next;
} AdjNode;

typedef struct {
    AdjNode *adj[GRAPH_MAX_VERTICES]; /* cabeças das listas de adjacência */
    int      num_vertices;
    int      num_edges;
} Graph;

/* Aloca e retorna um grafo com num_vertices vértices (0 .. num_vertices-1).
 * Requer: 1 <= num_vertices <= GRAPH_MAX_VERTICES */
Graph *graph_create(int num_vertices);

/* Adiciona aresta dirigida from -> to.
 * Retorna 0 em sucesso, -1 se vértice inválido ou aresta já existe */
int graph_add_edge(Graph *graph, int from, int to);

/* Remove aresta dirigida from -> to.
 * Retorna 0 em sucesso, -1 se não encontrada */
int graph_remove_edge(Graph *graph, int from, int to);

/* Retorna 1 se existe aresta from -> to, 0 caso contrário */
int graph_has_edge(const Graph *graph, int from, int to);

/* Busca em Largura (BFS) a partir de start — visita por nível */
void graph_bfs(const Graph *graph, int start);

/* Busca em Profundidade (DFS) a partir de start — visita por ramo */
void graph_dfs(const Graph *graph, int start);

/* Imprime a lista de adjacência completa */
void graph_print(const Graph *graph);

/* Libera todas as listas de adjacência e a estrutura do grafo */
void graph_free(Graph *graph);

#endif /* GRAPH_H */
