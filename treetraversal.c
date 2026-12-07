#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};

/* Create Tree by Inserting Nodes */
struct node *insert(struct node *root, int value)
{
    if(root == NULL)
    {
        root = (struct node *)malloc(sizeof(struct node));

        if(root == NULL)
        {
            printf("\nMemory allocation failed!");
            exit(1);
        }

        root->data = value;
        root->left = NULL;
        root->right = NULL;
    }
    else if(value < root->data)
    {
        root->left = insert(root->left, value);
    }
    else if(value > root->data)
    {
        root->right = insert(root->right, value);
    }

    return root;
}

/* Inorder Traversal */
void inorder(struct node *root)
{
    if(root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

/* Preorder Traversal */
void preorder(struct node *root)
{
    if(root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

/* Postorder Traversal */
void postorder(struct node *root)
{
    if(root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

/* Main Function */
void main()
{
    struct node *root = NULL;
    int n, i, value, ch;

    clrscr();

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("\nInvalid number of nodes!");
        getch();
        return;
    }

    for(i = 0; i < n; i++)
    {
        printf("Enter value: ");
        scanf("%d", &value);

        root = insert(root, value);
    }

    do
    {
        printf("\n\n----- TRAVERSAL MENU -----");
        printf("\n1. Inorder Traversal");
        printf("\n2. Preorder Traversal");
        printf("\n3. Postorder Traversal");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                printf("\nInorder: ");
                inorder(root);
                break;

            case 2:
                printf("\nPreorder: ");
                preorder(root);
                break;

            case 3:
                printf("\nPostorder: ");
                postorder(root);
                break;

            case 4:
                printf("\nExiting program...");
                break;

            default:
                printf("\nInvalid choice!");
        }

    }while(ch != 4);

    getch();
}
