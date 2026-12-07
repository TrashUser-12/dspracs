#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

#define MAX 50

struct node
{
    int data;
    struct node *left;
    struct node *right;
};

struct node *root = NULL;
int count = 0;

/* Search for a Node */
struct node *search(struct node *temp, int key)
{
    struct node *p;

    if(temp == NULL)
        return NULL;

    if(temp->data == key)
        return temp;

    p = search(temp->left, key);

    if(p != NULL)
        return p;

    return search(temp->right, key);
}

/* Create Binary Tree */
void create(struct node **link)
{
    int data;

    while(1)
    {
        scanf("%d", &data);

        if(data == -1)
            return;

        if(count == MAX)
        {
            printf("\nTree is full!");
            return;
        }

        if(search(root, data) == NULL)
            break;

        printf("Duplicate value! Enter another value: ");
    }

    *link = (struct node *)malloc(sizeof(struct node));

    if(*link == NULL)
    {
        printf("\nMemory allocation failed!");
        exit(1);
    }

    (*link)->data = data;
    (*link)->left = NULL;
    (*link)->right = NULL;

    count++;

    printf("Enter left child of %d (-1 for NULL): ",
           data);

    create(&(*link)->left);

    printf("Enter right child of %d (-1 for NULL): ",
           data);

    create(&(*link)->right);
}

/* Insert Node */
void insert()
{
    struct node *newnode, *parent;
    int data, key, side;

    if(count == MAX)
    {
        printf("\nTree is full!");
        return;
    }

    printf("\nEnter value to insert: ");
    scanf("%d", &data);

    if(data == -1 || search(root, data) != NULL)
    {
        printf("\nInvalid or duplicate value!");
        return;
    }

    if(root != NULL)
    {
        printf("Enter parent node: ");
        scanf("%d", &key);

        parent = search(root, key);

        if(parent == NULL)
        {
            printf("\nParent not found!");
            return;
        }

        printf("\n1. Left Child");
        printf("\n2. Right Child");
        printf("\nEnter choice: ");
        scanf("%d", &side);

        if(side != 1 && side != 2)
        {
            printf("\nInvalid choice!");
            return;
        }

        if((side == 1 && parent->left != NULL) ||
           (side == 2 && parent->right != NULL))
        {
            printf("\nChild already exists!");
            return;
        }
    }

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("\nMemory allocation failed!");
        return;
    }

    newnode->data = data;
    newnode->left = NULL;
    newnode->right = NULL;

    if(root == NULL)
        root = newnode;
    else if(side == 1)
        parent->left = newnode;
    else
        parent->right = newnode;

    count++;

    printf("\nNode inserted successfully!");
}

/* Delete Node */
void delete_node()
{
    struct node *queue[MAX], *parents[MAX];
    struct node *temp, *target, *parent;
    int key, front, rear;

    if(root == NULL)
    {
        printf("\nTree is empty!");
        return;
    }

    printf("\nEnter value to delete: ");
    scanf("%d", &key);

    target = search(root, key);

    if(target == NULL)
    {
        printf("\nNode not found!");
        return;
    }

    front = 0;
    rear = 0;

    queue[rear] = root;
    parents[rear] = NULL;

    /* Find deepest rightmost node */
    while(front <= rear)
    {
        temp = queue[front];
        parent = parents[front];
        front++;

        if(temp->left != NULL)
        {
            rear++;
            queue[rear] = temp->left;
            parents[rear] = temp;
        }

        if(temp->right != NULL)
        {
            rear++;
            queue[rear] = temp->right;
            parents[rear] = temp;
        }
    }

    /* Replace target with deepest node */
    target->data = temp->data;

    /* Disconnect deepest node */
    if(parent == NULL)
        root = NULL;
    else if(parent->left == temp)
        parent->left = NULL;
    else
        parent->right = NULL;

    free(temp);
    count--;

    printf("\nNode deleted successfully!");
}

/* Display Binary Tree using Inorder */
void display(struct node *temp)
{
    if(temp != NULL)
    {
        display(temp->left);
        printf("%d ", temp->data);
        display(temp->right);
    }
}

/* Release Tree Memory */
void clear(struct node *temp)
{
    if(temp != NULL)
    {
        clear(temp->left);
        clear(temp->right);
        free(temp);
    }
}

/* Main Function */
void main()
{
    int ch;

    clrscr();

    do
    {
        printf("\n\n----- BINARY TREE MENU -----");
        printf("\n1. Create");
        printf("\n2. Insert");
        printf("\n3. Delete");
        printf("\n4. Display");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                clear(root);
                root = NULL;
                count = 0;

                printf("\nEnter root (-1 for NULL): ");
                create(&root);

                printf("\nBinary tree created!");
                break;

            case 2:
                insert();
                break;

            case 3:
                delete_node();
                break;

            case 4:
                if(root == NULL)
                {
                    printf("\nTree is empty!");
                }
                else
                {
                    printf("\nInorder: ");
                    display(root);
                }
                break;

            case 5:
                clear(root);
                root = NULL;

                printf("\nExiting program...");
                break;

            default:
                printf("\nInvalid choice!");
        }

    }while(ch != 5);

    getch();
}
