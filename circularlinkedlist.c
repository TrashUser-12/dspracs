#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;
struct node *tail = NULL;

/* Allocate New Node */
struct node *getnode()
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("\nMemory allocation failed!");
        exit(1);
    }

    printf("Enter data: ");
    scanf("%d", &newnode->data);

    newnode->next = NULL;

    return newnode;
}

/* Find Node at Given Position */
struct node *getpos(int pos)
{
    struct node *temp;
    int i;

    if(head == NULL || pos <= 0)
        return NULL;

    temp = head;

    for(i = 1; i < pos; i++)
    {
        temp = temp->next;

        if(temp == head)
            return NULL;
    }

    return temp;
}

/* Insert at Beginning */
void insert_begin()
{
    struct node *newnode;

    newnode = getnode();

    if(head == NULL)
    {
        head = newnode;
        tail = newnode;
        newnode->next = head;
    }
    else
    {
        newnode->next = head;
        head = newnode;
        tail->next = head;
    }
}

/* Insert at End */
void insert_end()
{
    struct node *newnode;

    newnode = getnode();

    if(head == NULL)
    {
        head = newnode;
        tail = newnode;
        newnode->next = head;
    }
    else
    {
        newnode->next = head;
        tail->next = newnode;
        tail = newnode;
    }
}

/* Creation of Circular Linked List */
void create()
{
    struct node *temp;
    int n, i;

    printf("\nEnter number of nodes: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("\nInvalid number of nodes!");
        return;
    }

    /* Break circular link before freeing */
    if(tail != NULL)
        tail->next = NULL;

    while(head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }

    tail = NULL;

    for(i = 0; i < n; i++)
        insert_end();

    printf("\nCircular linked list created!");
}

/* Insert Before Specific Position */
void insert_before()
{
    struct node *temp, *newnode;
    int pos;

    printf("\nEnter position before which to insert: ");
    scanf("%d", &pos);

    if(getpos(pos) == NULL)
    {
        printf("\nInvalid position!");
        return;
    }

    if(pos == 1)
    {
        insert_begin();
        return;
    }

    temp = getpos(pos - 1);

    newnode = getnode();

    newnode->next = temp->next;
    temp->next = newnode;
}

/* Insert After Specific Position */
void insert_after()
{
    struct node *temp, *newnode;
    int pos;

    printf("\nEnter position after which to insert: ");
    scanf("%d", &pos);

    temp = getpos(pos);

    if(temp == NULL)
    {
        printf("\nInvalid position!");
        return;
    }

    if(temp == tail)
    {
        insert_end();
        return;
    }

    newnode = getnode();

    newnode->next = temp->next;
    temp->next = newnode;
}

/* Delete at Beginning */
void delete_begin()
{
    struct node *temp;

    if(head == NULL)
    {
        printf("\nList is empty!");
        return;
    }

    temp = head;

    if(head == tail)
    {
        head = NULL;
        tail = NULL;
    }
    else
    {
        head = head->next;
        tail->next = head;
    }

    printf("\nDeleted node: %d", temp->data);

    free(temp);
}

/* Delete at End */
void delete_end()
{
    struct node *temp, *del;

    if(head == NULL)
    {
        printf("\nList is empty!");
        return;
    }

    if(head == tail)
    {
        delete_begin();
        return;
    }

    temp = head;

    while(temp->next != tail)
        temp = temp->next;

    del = tail;

    tail = temp;
    tail->next = head;

    printf("\nDeleted node: %d", del->data);

    free(del);
}

/* Delete Before Specific Position */
void delete_before()
{
    struct node *temp, *del;
    int pos;

    printf("\nEnter position before which to delete: ");
    scanf("%d", &pos);

    if(getpos(pos) == NULL || head == tail)
    {
        printf("\nInvalid position or insufficient nodes!");
        return;
    }

    if(pos == 1)
    {
        delete_end();
        return;
    }

    if(pos == 2)
    {
        delete_begin();
        return;
    }

    temp = getpos(pos - 2);

    del = temp->next;

    temp->next = del->next;

    printf("\nDeleted node: %d", del->data);

    free(del);
}

/* Delete After Specific Position */
void delete_after()
{
    struct node *temp, *del;
    int pos;

    printf("\nEnter position after which to delete: ");
    scanf("%d", &pos);

    temp = getpos(pos);

    if(temp == NULL || head == tail)
    {
        printf("\nInvalid position or insufficient nodes!");
        return;
    }

    if(temp == tail)
    {
        delete_begin();
        return;
    }

    if(temp->next == tail)
    {
        delete_end();
        return;
    }

    del = temp->next;

    temp->next = del->next;

    printf("\nDeleted node: %d", del->data);

    free(del);
}

/* Display Circular Linked List */
void display()
{
    struct node *temp;

    if(head == NULL)
    {
        printf("\nList is empty!");
        return;
    }

    temp = head;

    printf("\nCircular Linked List: ");

    do
    {
        printf("%d -> ", temp->data);
        temp = temp->next;

    }while(temp != head);

    printf("HEAD");
}

/* Main Function */
void main()
{
    int ch;

    clrscr();

    do
    {
        printf("\n\n--- CIRCULAR LINKED LIST MENU ---");
        printf("\n1. Create Linked List");
        printf("\n2. Insert at Beginning");
        printf("\n3. Insert Before Position");
        printf("\n4. Insert After Position");
        printf("\n5. Insert at End");
        printf("\n6. Delete at Beginning");
        printf("\n7. Delete Before Position");
        printf("\n8. Delete After Position");
        printf("\n9. Delete at End");
        printf("\n10. Display");
        printf("\n11. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                create();
                break;

            case 2:
                insert_begin();
                break;

            case 3:
                insert_before();
                break;

            case 4:
                insert_after();
                break;

            case 5:
                insert_end();
                break;

            case 6:
                delete_begin();
                break;

            case 7:
                delete_before();
                break;

            case 8:
                delete_after();
                break;

            case 9:
                delete_end();
                break;

            case 10:
                display();
                break;

            case 11:
                printf("\nExiting program...");
                break;

            default:
                printf("\nInvalid choice!");
        }

    }while(ch != 11);

    getch();
}