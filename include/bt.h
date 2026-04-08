#include <stdio.h>
#include <time.h>
#include <stdlib.h>

typedef struct Node {
    struct Node *left, *right;
    int freq;
    char ch;
} node_t;

int qfun(const void *first, const void *second);

node_t *create_bt(node_t ***nodes, int *n);
node_t *get_node(char ch);
void freetree(node_t *root);
void inorder(node_t *root);
void printnodes(node_t *nodes[], int start, int end);
