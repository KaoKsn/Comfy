#include "../include/create_bt.h"

int qfun(const void *first, const void *second) {
    const node_t *a = *(node_t **)first, *b = *(node_t **)second;
    if (a->freq > b->freq)
        return 1;
    else if (a->freq < b->freq)
        return -1;
    else
        return 0;
}
int main(int argc, char **argv) {
    int n;
    srand(time(NULL));
    if (argc == 1)
        n = 26;
    else
        n = atoi(argv[1]);
    node_t **nodes = calloc(n, sizeof(node_t *));
    if (nodes == NULL)
        return 1;
    for (int i = 0; i < n; i++) {
        nodes[i] = get_node(rand() % 50 + 1, 'a' + i);
        if (nodes[i] == NULL) {
            for (int j = 0; j < i; j++)
                free(nodes[j]);
            return 1;
        }
    }
    // Create the huffman tree.
    node_t *root = create_bt(&nodes, &n);

    printf("Inorder:\t");
    inorder(root);
    printf("\n");
    freetree(root);
    free(nodes);
    return 0;
}

// Print the values in each node.
void printnodes(node_t *nodes[], int n)
{
    for (int i = 0; i < n; i++) {
        if (nodes[i]) {
            printf("%d\t", nodes[i]->freq);
        }
    }
    printf("\n");
}

// Create a node.
node_t *get_node(int freq, char ch) {
    node_t *node = malloc(sizeof(node_t));
    if (node == NULL)
        return NULL;
    node->freq = freq;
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

void freenodes(node_t *nodes[], int n) {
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
