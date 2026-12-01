#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key, height;
    struct Node *left, *right;
} Node;

int height(Node *n) { return n ? n->height : 0; }
int max(int a, int b) { return a > b ? a : b; }
int balance(Node *n) { return height(n->left) - height(n->right); }
void update(Node *n) { n->height = 1 + max(height(n->left), height(n->right)); }

Node *newNode(int key) {
    Node *n = malloc(sizeof(Node));
    n->key = key;
    n->height = 1;
    n->left = n->right = NULL;
    return n;
}

Node *rotateRight(Node *y) {
    Node *x = y->left;
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
}

Node *rotateLeft(Node *x) {
    Node *y = x->right;
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    return y;
}

Node *insert(Node *root, int key) {
    if (!root) return newNode(key);
    if (key < root->key) root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    else return root;

    update(root);
    int bf = balance(root);

    if (bf > 1 && key < root->left->key)
        return rotateRight(root);
    if (bf < -1 && key > root->right->key)
        return rotateLeft(root);
    if (bf > 1 && key > root->left->key) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if (bf < -1 && key < root->right->key) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
    return root;
}

void preorder(Node *n) {
    if (!n) return;
    printf("%d(%d) ", n->key, balance(n));
    preorder(n->left);
    preorder(n->right);
}

int main(void) {
    int keys[] = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70, 44};
    Node *root = NULL;

    for (int i = 0; i < 11; i++)
        root = insert(root, keys[i]);

    preorder(root);
    return 0;
}
