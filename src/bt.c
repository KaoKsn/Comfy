#include "../include/bt.h"

// Quick Sort compare function.
int qfun(const void *first, const void *second) {
    const node_t *a = *(node_t **)first, *b = *(node_t **)second;
    if (a->freq > b->freq)
        return 1;
    else if (a->freq < b->freq)
        return -1;
    else
        return 0;
}

// Print the values in each node.
void printnodes(node_t *nodes[], int start, int end)
{
    if (start < 0 || end > 128)
        return;
    for (int i = start; i < end; i++) {
        if (nodes[i])
            printf("%c occurs %d times\n", nodes[i]->ch, nodes[i]->freq);
    }
    printf("\n");
}

// Create a node.
node_t *get_node(char ch) {
    node_t *node = malloc(sizeof(node_t));
    if (node == NULL)
        return NULL;
    node->freq = 0;
    node->ch = ch;
    node->left = node->right = NULL;
    return node;
}

// Create the huffman tree.
node_t *create_bt(node_t ***nodes, int *n) {
    if (*n == 0)
        return NULL;
    else if (*n == 1)
        return (*nodes)[0];
    qsort(*nodes, *n, sizeof(nodes[0]), qfun);
    while (*n > 1) {
        // Merge the first two nodes.
        node_t *node = malloc(sizeof(node_t));
        if (node == NULL) {
            freetree((*nodes)[0]);
            // Clear the partial array.
            for (int i = 1; i < *n; i++) {
                free((*nodes)[i]);
                (*nodes)[i] = NULL;
            }
            fprintf(stderr, "\n");
            return NULL;
        }
        node->freq = (*nodes)[0]->freq + (*nodes)[1]->freq;
        node->left = (*nodes)[0];
        node->right = (*nodes)[1];

        // Replace the first two nodes with the combined node.
        (*nodes)[0] = node;
        for (int i = 1; i < *n - 1; i++)
            (*nodes)[i] = (*nodes)[i+1];
        *n -= 1;
        node_t **tmp = realloc(*nodes, (*n) * sizeof(node_t *));
        if (tmp == NULL)
            // Free resources.
            return NULL;
        *nodes = tmp;

        // Sort the new list.
        qsort(*nodes, *n, sizeof(nodes[0]), qfun);
    }
    return (*nodes)[0];
}

void freenodelist(node_t *nodes[], int n) {
    if (nodes) {
        for (int i = 0; i < n; i++)
            free(nodes[i]);
        free(nodes);
    }
}
void freetree(node_t *root) {
    if (root) {
        freetree(root->left);
        freetree(root->right);
        free(root);
    }
}
void inorder(node_t *root) {
    if (root) {
        inorder(root->left);
        printf("%d\t", root->freq);
        inorder(root->right);
    }
}
