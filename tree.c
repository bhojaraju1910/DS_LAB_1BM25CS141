#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};

typedef struct node NODE;

NODE* CREATE()
{
    NODE *temp;

    temp = (NODE*)malloc(sizeof(NODE));

    if (temp == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    printf("Enter data: ");
    scanf("%d", &temp->data);

    temp->left = NULL;
    temp->right = NULL;

    return temp;
}

void INSERT(NODE *root, NODE *temp)
{
    if (temp->data < root->data)
    {
        if (root->left != NULL)
            INSERT(root->left, temp);
        else
            root->left = temp;
    }

    else if (temp->data > root->data)
    {
        if (root->right != NULL)
            INSERT(root->right, temp);
        else
            root->right = temp;
    }

    else
    {
        printf("Duplicate element not allowed\n");
        free(temp);
    }
}


void PREORDER(NODE *root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);

        PREORDER(root->left);

        PREORDER(root->right);
    }
}

void INORDER(NODE *root)
{
    if (root != NULL)
    {
        INORDER(root->left);

        printf("%d ", root->data);

        INORDER(root->right);
    }
}
void POSTORDER(NODE *root)
{
    if (root != NULL)
    {
        POSTORDER(root->left);

        POSTORDER(root->right);

        printf("%d ", root->data);
    }
}


NODE* SEARCH(NODE *root, int key)
{
    if (root == NULL)
        return NULL;

    if (root->data == key)
        return root;

    if (key < root->data)
        return SEARCH(root->left, key);

    else
        return SEARCH(root->right, key);
}


int main()
{
    char ch;
    int key;

    NODE *root = NULL;
    NODE *temp;
    NODE *result;

    do
    {
        temp = CREATE();

        if (root == NULL)
            root = temp;
        else
            INSERT(root, temp);

        printf("Do you want to enter more (y/n)? ");
        scanf(" %c", &ch);

    } while (ch == 'y' || ch == 'Y');

    printf("\nPreorder Traversal: ");
    PREORDER(root);

    printf("\nInorder Traversal: ");
    INORDER(root);

    printf("\nPostorder Traversal: ");
    POSTORDER(root);

    printf("\n\nEnter element to search: ");
    scanf("%d", &key);

    result = SEARCH(root, key);

    if (result == NULL)
        printf("Element not found\n");
    else
        printf("Element found\n");

    return 0;
}
