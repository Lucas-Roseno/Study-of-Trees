#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int value;
    struct Node *left;
    struct Node *right;
} Node;

Node *newNode(int value)
{
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL)
    {
        fprintf(stderr, "Allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

Node *insert(Node *root, int value)
{
    if (root == NULL)
    {
        return newNode(value);
    }

    if (value < root->value)
    {
        root->left = insert(root->left, value);
    }
    else if (value > root->value)
    {
        root->right = insert(root->right, value);
    }
    else
    {
        return root;
    }
    return root;
}

void pre_Order(Node *root)
{
    if (root != NULL)
    {
        printf(" %d", root->value);
        pre_Order(root->left);
        pre_Order(root->right);
    }
}

void in_Level(Node* root){
    
}

int main()
{
    Node *root = NULL;

    root = insert(root, 15);
    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 8);
    root = insert(root, 12);
    root = insert(root, 17);
    root = insert(root, 25);
    root = insert(root, 16);

    printf("\nTree in pre-order view: \n");
    printf("[");
    pre_Order(root);
    printf("]\n");
    return 0;
}