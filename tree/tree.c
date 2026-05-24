#include <stdio.h>
#include <stdlib.h>
#include "tree.h"

/* ---------- helpers internos ---------- */

static TreeNode *node_create(int data)
{
    TreeNode *node = malloc(sizeof(TreeNode));
    if (!node) {
        fprintf(stderr, "[tree] falha ao alocar no\n");
        exit(EXIT_FAILURE);
    }
    node->data  = data;
    node->left  = NULL;
    node->right = NULL;
    return node;
}

static TreeNode *insert_recursive(TreeNode *node, int data, int *inserted)
{
    if (node == NULL) { *inserted = 1; return node_create(data); }
    if (data < node->data)
        node->left  = insert_recursive(node->left,  data, inserted);
    else if (data > node->data)
        node->right = insert_recursive(node->right, data, inserted);
    /* duplicatas são ignoradas — *inserted permanece 0 */
    return node;
}

static int search_recursive(const TreeNode *node, int data)
{
    if (node == NULL)       return 0;
    if (data == node->data) return 1;
    if (data < node->data)  return search_recursive(node->left,  data);
    else                    return search_recursive(node->right, data);
}

/* Encontra o nó com o menor valor na subárvore */
static TreeNode *find_min_node(TreeNode *node)
{
    while (node->left != NULL)
        node = node->left;
    return node;
}

static TreeNode *remove_recursive(TreeNode *node, int data, int *found)
{
    if (node == NULL) return NULL;

    if (data < node->data) {
        node->left  = remove_recursive(node->left,  data, found);
    } else if (data > node->data) {
        node->right = remove_recursive(node->right, data, found);
    } else {
        *found = 1;

        /* Caso 1: folha */
        if (node->left == NULL && node->right == NULL) {
            free(node);
            return NULL;
        }
        /* Caso 2a: só filho direito */
        if (node->left == NULL) {
            TreeNode *child = node->right;
            free(node);
            return child;
        }
        /* Caso 2b: só filho esquerdo */
        if (node->right == NULL) {
            TreeNode *child = node->left;
            free(node);
            return child;
        }
        /* Caso 3: dois filhos — substitui pelo sucessor em-ordem (mínimo da direita) */
        TreeNode *successor = find_min_node(node->right);
        node->data  = successor->data;
        node->right = remove_recursive(node->right, successor->data, found);
    }
    return node;
}

static void inorder_recursive(const TreeNode *node)
{
    if (node == NULL) return;
    inorder_recursive(node->left);
    printf("%d ", node->data);
    inorder_recursive(node->right);
}

static void preorder_recursive(const TreeNode *node)
{
    if (node == NULL) return;
    printf("%d ", node->data);
    preorder_recursive(node->left);
    preorder_recursive(node->right);
}

static void postorder_recursive(const TreeNode *node)
{
    if (node == NULL) return;
    postorder_recursive(node->left);
    postorder_recursive(node->right);
    printf("%d ", node->data);
}

static int height_recursive(const TreeNode *node)
{
    if (node == NULL) return -1;
    int left_h  = height_recursive(node->left);
    int right_h = height_recursive(node->right);
    return 1 + (left_h > right_h ? left_h : right_h);
}

static void free_recursive(TreeNode *node)
{
    if (node == NULL) return;
    free_recursive(node->left);
    free_recursive(node->right);
    free(node);
}

/* ---------- API pública ---------- */

BST *bst_create(void)
{
    BST *bst = malloc(sizeof(BST));
    if (!bst) {
        fprintf(stderr, "[tree] falha ao alocar BST\n");
        exit(EXIT_FAILURE);
    }
    bst->root = NULL;
    bst->size = 0;
    return bst;
}

void bst_insert(BST *bst, int data)
{
    int inserted = 0;
    bst->root = insert_recursive(bst->root, data, &inserted);
    if (inserted) bst->size++;
}

int bst_search(const BST *bst, int data)
{
    return search_recursive(bst->root, data);
}

int bst_remove(BST *bst, int data)
{
    int found = 0;
    bst->root = remove_recursive(bst->root, data, &found);
    if (found) bst->size--;
    return found ? 0 : -1;
}

void bst_traverse_inorder(const BST *bst)
{
    printf("Em-ordem    : ");
    inorder_recursive(bst->root);
    printf("\n");
}

void bst_traverse_preorder(const BST *bst)
{
    printf("Pre-ordem   : ");
    preorder_recursive(bst->root);
    printf("\n");
}

void bst_traverse_postorder(const BST *bst)
{
    printf("Pos-ordem   : ");
    postorder_recursive(bst->root);
    printf("\n");
}

int bst_height(const BST *bst)
{
    return height_recursive(bst->root);
}

int bst_min(const BST *bst, int *out)
{
    if (bst->root == NULL) return -1;
    *out = find_min_node(bst->root)->data;
    return 0;
}

int bst_max(const BST *bst, int *out)
{
    if (bst->root == NULL) return -1;
    TreeNode *cur = bst->root;
    while (cur->right != NULL)
        cur = cur->right;
    *out = cur->data;
    return 0;
}

void bst_free(BST *bst)
{
    free_recursive(bst->root);
    free(bst);
}
