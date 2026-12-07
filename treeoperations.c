#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};

/* Insert Node into Tree */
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

/* Copy Tree */
struct node *copy(struct node *root)
{
    struct node *newnode;

    if(root == NULL)
        return NULL;

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("\nMemory allocation failed!");
        exit(1);
    }

    newnode->data = root->data;

    newnode->left = copy(root->left);
    newnode->right = copy(root->right);

    return newnode;
}

/* Mirror Tree */
void mirror(struct node *root)
{
    struct node *temp;

    if(root != NULL)
    {
        temp = root->left;
        root->left = root->right;
        root->right = temp;

        mirror(root->left);
        mirror(root->right);
    }
}

/* Count Total Number of Nodes */
int count_nodes(struct node *root)
{
    if(root == NULL)
        return 0;

    return 1 + count_nodes(root->left)
             + count_nodes(root->right);
}

/* Count Leaf Nodes */
int count_leaf(struct node *root)
{
    if(root == NULL)
        return 0;

    if(root->left == NULL && root->right == NULL)
        return 1;

    return count_leaf(root->left)
         + count_leaf(root->right);
}

/* Display Tree using Inorder */
void display(struct node *root)
{
    if(root != NULL)
    {
        display(root->left);
        printf("%d ", root->data);
        display(root->right);
    }
}

/* Release Tree Memory */
void clear(struct node *root)
{
    if(root != NULL)
    {
        clear(root->left);
        clear(root->right);
        free(root);
    }
}

/* Main Function */
void main()
{
    struct node *root = NULL;
    struct node *root2 = NULL;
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

    printf("\nOriginal Tree: ");
    display(root);

    do
    {
        printf("\n\n----- TREE MENU -----");
        printf("\n1. Copy Tree");
        printf("\n2. Mirror Tree");
        printf("\n3. Count Total Nodes");
        printf("\n4. Count Leaf Nodes");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                clear(root2);
                root2 = copy(root);

                printf("\nCopied Tree: ");
                display(root2);
                break;

            case 2:
                mirror(root);

                printf("\nMirrored Tree: ");
                display(root);
                break;

            case 3:
                printf("\nTotal number of nodes: %d",
                       count_nodes(root));
                break;

            case 4:
                printf("\nNumber of leaf nodes: %d",
                       count_leaf(root));
                break;

            case 5:
                clear(root);
                clear(root2);

                printf("\nExiting program...");
                break;

            default:
                printf("\nInvalid choice!");
        }

    }while(ch != 5);

    getch();
}
