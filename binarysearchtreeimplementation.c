#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};

int found;

/* Insert Node into BST */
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

/* Create BST */
struct node *create(struct node *root)
{
    int n, i, value;

    printf("\nEnter number of nodes: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("\nInvalid number of nodes!");
        return root;
    }

    for(i = 0; i < n; i++)
    {
        printf("Enter value: ");
        scanf("%d", &value);

        root = insert(root, value);
    }

    return root;
}

/* Delete Node from BST */
struct node *deleteNode(struct node *root, int value)
{
    struct node *temp;

    if(root == NULL)
        return NULL;

    if(value < root->data)
    {
        root->left = deleteNode(root->left, value);
    }
    else if(value > root->data)
    {
        root->right = deleteNode(root->right, value);
    }
    else
    {
        found = 1;

        /* No child or only right child */
        if(root->left == NULL)
        {
            temp = root->right;
            free(root);
            return temp;
        }

        /* Only left child */
        if(root->right == NULL)
        {
            temp = root->left;
            free(root);
            return temp;
        }

        /* Node having two children */
        temp = root->right;

        while(temp->left != NULL)
        {
            temp = temp->left;
        }

        root->data = temp->data;

        root->right = deleteNode(root->right,
                                 temp->data);
    }

    return root;
}

/* Display BST using Inorder */
void display(struct node *root)
{
    if(root != NULL)
    {
        display(root->left);
        printf("%d ", root->data);
        display(root->right);
    }
}

/* Main Function */
void main()
{
    struct node *root = NULL;
    int ch, value;

    clrscr();

    do
    {
        printf("\n\n----- BST MENU -----");
        printf("\n1. Create BST");
        printf("\n2. Delete Node");
        printf("\n3. Display BST");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                root = create(root);
                break;

            case 2:
                if(root == NULL)
                {
                    printf("\nTree is empty!");
                    break;
                }

                printf("\nEnter value to delete: ");
                scanf("%d", &value);

                found = 0;
                root = deleteNode(root, value);

                if(found == 1)
                    printf("\nNode deleted successfully!");
                else
                    printf("\nValue not found!");

                break;

            case 3:
                if(root == NULL)
                    printf("\nTree is empty!");
                else
                {
                    printf("\nBST (Inorder): ");
                    display(root);
                }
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
