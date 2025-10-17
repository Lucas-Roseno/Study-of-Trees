#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int value;
    int height;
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
    node->height = 0;
    node->left = NULL;
    node->right = NULL;
    return node;
}

int getMaxHeight(Node *x, Node *y)
{
    int hx = (x != NULL) ? x->height : -1;
    int hy = (y != NULL) ? y->height : -1;
    return (hx > hy) ? hx : hy;
}

Node *rightRotate(Node *t)
{
    Node *aux = t->left;
    t->left = aux->right;
    aux->right = t;

    t->height = getMaxHeight(t->left, t->right) + 1;
    aux->height = getMaxHeight(aux->left, aux->right) + 1;
    return aux;
}

Node *leftRotate(Node *t)
{
    Node *aux = t->right;
    t->right = aux->left;
    aux->left = t;

    t->height = getMaxHeight(t->left, t->right) + 1;
    aux->height = getMaxHeight(aux->left, aux->right) + 1;
    return aux;
}

Node *doubleLeftRightRotate(Node *t)
{
    t->left = leftRotate(t->left);
    return rightRotate(t);
}

Node *doubleRightLeftRotate(Node *t)
{
    t->right = rightRotate(t->right);
    return leftRotate(t);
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

    int leftHeight = (root->left != NULL) ? root->left->height : -1;
    int rightHeight = (root->right != NULL) ? root->right->height : -1;
    int balance = leftHeight - rightHeight;

    if (balance == 2)
    {
        if (value < root->left->value)
        {
            root = rightRotate(root); // left - left
        }
        else
        {
            root = doubleLeftRightRotate(root); // left-right
        }
    }
    else if (balance == -2)
    {
        if (value > root->right->value)
        {
            root = leftRotate(root); // right - right
        }
        else
        {
            root = doubleRightLeftRotate(root); // right - left
        }
    }
    root->height = getMaxHeight(root->left, root->right) + 1;
    return root;
}


Node* predecessor(Node* t){
    while (t != NULL && t->right != NULL)
    {
        t = t->right;
    }
    return t;
}

Node* remove(Node* root, int value){
    if (root == NULL)
    {
        return NULL;
    }

    if (value < root->value)
    {
        root->left = remove(root->left, value);
    }else if (value > root->value)
    {
        root->right = remove(root->right, value);
    }else{
        if(root->height == 0){ //son node
            free(root);
            return NULL;
        }

        Node* aux;
        if (root->right == NULL) // 1 son in the left or 0
        {
            aux = root->left;
            return aux;    
        }
        



    }
    
    
    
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

int main()
{
    Node *root = NULL;

    int values[] = {10, 2, 7, 5, 3, 9, 16, 4, 11, 1, 6, 23, 14};

    for (int i = 0; i < 13; i++)
    {
        root = insert(root, values[i]);
    }

    printf("\nTree in pre-order view: \n");
    printf("[");
    pre_Order(root);
    printf("]\n");
    return 0;
}