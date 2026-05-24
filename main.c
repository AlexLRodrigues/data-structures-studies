#include <stdio.h>
#include <stdlib.h>

#include "list/list.h"
#include "stack/stack.h"
#include "queue/queue.h"
#include "tree/tree.h"
#include "graph/graph.h"

static void section(const char *title)
{
    printf("\n--- %s ---\n", title);
}

static void pause_and_continue(void)
{
    printf("\n[Pressione ENTER para continuar]");
    while (getchar() != '\n');
}

/* =========================================================
 * Demo: Lista Duplamente Encadeada
 * Demonstra insercao nas duas extremidades, acesso por indice,
 * busca, remocao por valor e pop das extremidades.
 * ========================================================= */
static void demo_list(void)
{
    printf("\n========================================\n");
    printf("  DEMO - LISTA DUPLAMENTE ENCADEADA\n");
    printf("========================================\n");

    List *list = list_create();

    section("Inserindo 10, 20, 30 no final (push_back)");
    list_push_back(list, 10);
    list_push_back(list, 20);
    list_push_back(list, 30);
    list_print(list);

    section("Inserindo 5 e 1 no inicio (push_front)");
    list_push_front(list, 5);
    list_push_front(list, 1);
    list_print(list);

    int val;
    section("Lendo elemento no indice 2 (list_get)");
    if (list_get(list, 2, &val) == 0)
        printf("  indice 2 = %d\n", val);

    section("Buscando valor 20 (list_contains)");
    printf("  20 esta na lista? %s\n", list_contains(list, 20) ? "Sim" : "Nao");
    printf("  99 esta na lista? %s\n", list_contains(list, 99) ? "Sim" : "Nao");

    section("Removendo valor 5 (list_remove_value)");
    list_remove_value(list, 5);
    list_print(list);

    section("Pop do inicio (list_pop_front)");
    list_pop_front(list, &val);
    printf("  removido: %d\n", val);
    list_print(list);

    section("Pop do final (list_pop_back)");
    list_pop_back(list, &val);
    printf("  removido: %d\n", val);
    list_print(list);

    list_free(list);
    printf("\n[Lista liberada com sucesso]\n");
    pause_and_continue();
}

/* =========================================================
 * Demo: Pilha Encadeada
 * Demonstra o comportamento LIFO: empilha 5 valores e
 * desempilha todos, mostrando a ordem inversa de saida.
 * Tambem exemplifica peek e is_empty.
 * ========================================================= */
static void demo_stack(void)
{
    printf("\n========================================\n");
    printf("  DEMO - PILHA ENCADEADA (LIFO)\n");
    printf("========================================\n");

    Stack *stack = stack_create();

    section("Empilhando 10, 20, 30, 40, 50 (push)");
    int values[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) {
        stack_push(stack, values[i]);
        printf("  push(%d) -> tamanho: %d\n", values[i], stack_size(stack));
    }
    stack_print(stack);

    int top;
    section("Espiando o topo sem remover (peek)");
    stack_peek(stack, &top);
    printf("  topo = %d\n", top);

    section("Desempilhando tudo (pop) - note a ordem LIFO");
    int val;
    while (!stack_is_empty(stack)) {
        stack_pop(stack, &val);
        printf("  pop -> %d\n", val);
    }

    section("Tentando pop em pilha vazia");
    int rc = stack_pop(stack, &val);
    printf("  resultado: %s\n", rc == -1 ? "erro: pilha vazia (esperado)" : "ok");

    stack_free(stack);
    printf("\n[Pilha liberada com sucesso]\n");
    pause_and_continue();
}

/* =========================================================
 * Demo: Fila Encadeada
 * Demonstra o comportamento FIFO: enfileira 5 valores e
 * desenfileira todos, mostrando que a ordem de saida e a
 * mesma de entrada.
 * ========================================================= */
static void demo_queue(void)
{
    printf("\n========================================\n");
    printf("  DEMO - FILA ENCADEADA (FIFO)\n");
    printf("========================================\n");

    Queue *queue = queue_create();

    section("Enfileirando A=1, B=2, C=3, D=4, E=5 (enqueue)");
    int values[] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i++) {
        queue_enqueue(queue, values[i]);
        printf("  enqueue(%d) -> tamanho: %d\n", values[i], queue_size(queue));
    }
    queue_print(queue);

    int front;
    section("Espiando a frente sem remover (peek_front)");
    queue_peek_front(queue, &front);
    printf("  frente = %d\n", front);

    section("Desenfileirando tudo (dequeue) - note a ordem FIFO");
    int val;
    while (!queue_is_empty(queue)) {
        queue_dequeue(queue, &val);
        printf("  dequeue -> %d\n", val);
    }

    section("Tentando dequeue em fila vazia");
    int rc = queue_dequeue(queue, &val);
    printf("  resultado: %s\n", rc == -1 ? "erro: fila vazia (esperado)" : "ok");

    queue_free(queue);
    printf("\n[Fila liberada com sucesso]\n");
    pause_and_continue();
}

/* =========================================================
 * Demo: Arvore Binaria de Busca (BST)
 * Demonstra insercao, os tres traversals, busca, min/max,
 * altura e remocao nos tres casos (folha, 1 filho, 2 filhos).
 *
 * Arvore construida:
 *
 *          50
 *         /  \
 *       30    70
 *      /  \   / \
 *    20   40 60  80
 *
 * ========================================================= */
static void demo_tree(void)
{
    printf("\n========================================\n");
    printf("  DEMO - ARVORE BINARIA DE BUSCA (BST)\n");
    printf("========================================\n");

    BST *bst = bst_create();

    section("Inserindo 50, 30, 70, 20, 40, 60, 80");
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++)
        bst_insert(bst, keys[i]);
    printf("  Arvore:\n");
    printf("          50\n");
    printf("         /  \\\n");
    printf("       30    70\n");
    printf("      /  \\   / \\\n");
    printf("    20   40 60  80\n");

    section("Traversals");
    bst_traverse_inorder(bst);    /* deve produzir ordem crescente */
    bst_traverse_preorder(bst);
    bst_traverse_postorder(bst);

    int v;
    section("Buscando valores (search)");
    printf("  40 existe? %s\n", bst_search(bst, 40) ? "Sim" : "Nao");
    printf("  99 existe? %s\n", bst_search(bst, 99) ? "Sim" : "Nao");

    section("Minimo, maximo e altura");
    bst_min(bst, &v); printf("  minimo  = %d\n", v);
    bst_max(bst, &v); printf("  maximo  = %d\n", v);
    printf("  altura  = %d\n", bst_height(bst));

    section("Remocao caso 1: folha (remove 20)");
    bst_remove(bst, 20);
    bst_traverse_inorder(bst);

    section("Remocao caso 2: no com 1 filho (remove 30 - ficou so filho direito 40)");
    bst_remove(bst, 30);
    bst_traverse_inorder(bst);

    section("Remocao caso 3: no com 2 filhos (remove 70 - sucessor e 80)");
    bst_remove(bst, 70);
    bst_traverse_inorder(bst);

    bst_free(bst);
    printf("\n[BST liberada com sucesso]\n");
    pause_and_continue();
}

/* =========================================================
 * Demo: Grafo Dirigido com Lista de Adjacencia
 * Constroi um grafo de 6 vertices representando dependencias:
 *
 *   0 -> 1 -> 3
 *   |         ^
 *   v         |
 *   2 -> 4 -> 5
 *
 * Demonstra add/remove de arestas, BFS e DFS.
 * ========================================================= */
static void demo_graph(void)
{
    printf("\n========================================\n");
    printf("  DEMO - GRAFO DIRIGIDO (LISTA DE ADJ.)\n");
    printf("========================================\n");

    Graph *g = graph_create(6);

    section("Construindo grafo com 6 vertices");
    graph_add_edge(g, 0, 1);
    graph_add_edge(g, 0, 2);
    graph_add_edge(g, 1, 3);
    graph_add_edge(g, 2, 4);
    graph_add_edge(g, 4, 5);
    graph_add_edge(g, 5, 3);
    printf("  Arestas: 0->1, 0->2, 1->3, 2->4, 4->5, 5->3\n");
    graph_print(g);

    section("Verificando arestas (has_edge)");
    printf("  0 -> 1 existe? %s\n", graph_has_edge(g, 0, 1) ? "Sim" : "Nao");
    printf("  1 -> 0 existe? %s\n", graph_has_edge(g, 1, 0) ? "Sim" : "Nao");
    printf("  3 -> 5 existe? %s\n", graph_has_edge(g, 3, 5) ? "Sim" : "Nao");

    section("BFS e DFS a partir do vertice 0");
    graph_bfs(g, 0);
    graph_dfs(g, 0);

    section("Removendo aresta 0->2 e refazendo travessias");
    graph_remove_edge(g, 0, 2);
    graph_print(g);
    graph_bfs(g, 0);
    graph_dfs(g, 0);
    printf("  (vertices 2, 4 e 5 ficam inacessiveis a partir de 0)\n");

    graph_free(g);
    printf("\n[Grafo liberado com sucesso]\n");
    pause_and_continue();
}

/* =========================================================
 * Menu principal
 * ========================================================= */

static void print_menu(void)
{
    printf("\n+--------------------------------------+\n");
    printf("|   ESTRUTURAS DE DADOS EM C           |\n");
    printf("+--------------------------------------+\n");
    printf("|  1. Lista Duplamente Encadeada       |\n");
    printf("|  2. Pilha Encadeada (LIFO)           |\n");
    printf("|  3. Fila Encadeada  (FIFO)           |\n");
    printf("|  4. Arvore Binaria de Busca (BST)    |\n");
    printf("|  5. Grafo Dirigido (Lista de Adj.)   |\n");
    printf("|  6. Rodar todos os demos             |\n");
    printf("|  0. Sair                             |\n");
    printf("+--------------------------------------+\n");
    printf("Escolha: ");
}

int main(void)
{
    int choice;
    do {
        print_menu();
        if (scanf("%d", &choice) != 1) { choice = -1; }
        /* descarta o '\n' que sobra no buffer */
        while (getchar() != '\n');

        switch (choice) {
            case 1: demo_list();  break;
            case 2: demo_stack(); break;
            case 3: demo_queue(); break;
            case 4: demo_tree();  break;
            case 5: demo_graph(); break;
            case 6:
                demo_list();
                demo_stack();
                demo_queue();
                demo_tree();
                demo_graph();
                break;
            case 0:
                printf("\nAte logo!\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while (choice != 0);

    return EXIT_SUCCESS;
}
