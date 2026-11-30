#include <stdio.h>
#include <stdlib.h>

/* Structure representing one AVL tree node */
struct Node {
    int key;
    struct Node *left;
    struct Node *right;
    int height;
};

/* Return the height of a node */
int height(struct Node *node) {
    if (node == NULL)
        return 0;
    return node->height;
}

/* Return the larger of two integers */
int max(int a, int b) {
    return (a > b) ? a : b;
}

/* Create and initialise a new node */
struct Node *newNode(int key) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));

    if (node == NULL) {
        printf("Memory allocation failed.\\n");
        exit(1);
    }

    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;

    return node;
}

/* Balance factor = left subtree height - right subtree height */
int getBalance(struct Node *node) {
    if (node == NULL)
        return 0;
    return height(node->left) - height(node->right);
}

/* Right rotation: used for an LL imbalance */
struct Node *rightRotate(struct Node *y) {
    struct Node *x = y->left;
    struct Node *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

/* Left rotation: used for an RR imbalance */
struct Node *leftRotate(struct Node *x) {
    struct Node *y = x->right;
    struct Node *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

/* Insert a key and restore AVL balance when necessary */
struct Node *insert(struct Node *node, int key) {
    /* 1. Perform ordinary Binary Search Tree insertion */
    if (node == NULL)
        return newNode(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;  /* Ignore duplicate keys */

    /* 2. Update the height of the current node */
    node->height = 1 + max(height(node->left), height(node->right));

    /* 3. Find the balance factor */
    int balance = getBalance(node);

    /* 4. Identify and correct the four imbalance cases */

    /* LL case: insertion in the left subtree of the left child */
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    /* RR case: insertion in the right subtree of the right child */
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    /* LR case: insertion in the right subtree of the left child */
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    /* RL case: insertion in the left subtree of the right child */
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;  /* Tree is already balanced */
}

/* Display the tree in sorted order */
void inorder(struct Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}

/* Free dynamically allocated memory */
void freeTree(struct Node *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main(void) {
    struct Node *root = NULL;
    int values[] = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70, 44};
    int n = sizeof(values) / sizeof(values[0]);
    int i;

    printf("AVL TREE INSERTION AND BALANCING\\n");
    printf("Elements inserted: ");

    for (i = 0; i < n; i++) {
        printf("%d ", values[i]);
        root = insert(root, values[i]);
    }

    printf("\\nInorder traversal: ");
    inorder(root);
    printf("\\n");

    freeTree(root);
    return 0;
}
