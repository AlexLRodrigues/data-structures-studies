#ifndef TREE_H
#define TREE_H

/* =========================================================
 * Árvore Binária de Busca (BST)
 * Propriedade: esquerda < raiz < direita em cada subárvore.
 * Busca, inserção e remoção: O(h), onde h é a altura.
 * ========================================================= */

typedef struct TreeNode {
    int              data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

typedef struct {
    TreeNode *root;
    int       size;
} BST;

/* Aloca e retorna uma BST vazia */
BST *bst_create(void);

/* Insere data mantendo a propriedade BST — O(h) */
void bst_insert(BST *bst, int data);

/* Retorna 1 se data está na árvore, 0 caso contrário — O(h) */
int bst_search(const BST *bst, int data);

/* Remove data da árvore (trata os 3 casos: folha, 1 filho, 2 filhos).
 * Retorna 0 em sucesso, -1 se não encontrado */
int bst_remove(BST *bst, int data);

/* Traversal em-ordem (esq → raiz → dir): produz saída ordenada */
void bst_traverse_inorder(const BST *bst);

/* Traversal pré-ordem (raiz → esq → dir): útil para serializar a árvore */
void bst_traverse_preorder(const BST *bst);

/* Traversal pós-ordem (esq → dir → raiz): útil para liberar nós */
void bst_traverse_postorder(const BST *bst);

/* Retorna a altura da árvore (árvore vazia = -1, folha = 0) */
int bst_height(const BST *bst);

/* Lê o menor valor em *out — O(h).
 * Retorna 0 em sucesso, -1 se a árvore estiver vazia */
int bst_min(const BST *bst, int *out);

/* Lê o maior valor em *out — O(h).
 * Retorna 0 em sucesso, -1 se a árvore estiver vazia */
int bst_max(const BST *bst, int *out);

/* Libera todos os nós e a estrutura da BST */
void bst_free(BST *bst);

#endif /* TREE_H */
