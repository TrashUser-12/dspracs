#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *prev;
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

    newnode->prev = NULL;
    newnode->next = NULL;

    return newnode;
}

/* Find Node at Given Position */
struct node *getpos(int pos)
{
    struct node *temp;
    int i;

    if(pos <= 0)
        return NULL;

    temp = head;

    for(i = 1; i < pos && temp != NULL; i++)
        temp = temp->next;

    return temp;
}

/* Insert at Beginning */
void insert_begin()
{
    struct node *newnode;

    newnode = getnode();

    newnode->next = head;

    if(head == NULL)
        tail = newnode;
    else
        head->prev = newnode;

    head = newnode;
}

/* Insert at End */
void insert_end()
{
    struct node *newnode;

    newnode = getnode();

    newnode->prev = tail;

    if(tail == NULL)
        head = newnode;
    else
        tail->next = newnode;

    tail = newnode;
}

/* Creation of Doubly Linked List */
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

    /* Delete existing list */
    while(head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }

    tail = NULL;

    for(i = 0; i < n; i++)
        insert_end();

    printf("\nLinked list created successfully!");
}

/* Insert Before Specific Position */
void insert_before()
{
    struct node *temp, *newnode;
    int pos;

    printf("\nEnter position before which to insert: ");
    scanf("%d", &pos);

    temp = getpos(pos);

    if(temp == NULL)
    {
        printf("\nInvalid position!");
        return;
    }

    if(temp == head)
    {
        insert_begin();
        return;
    }

    newnode = getnode();

    newnode->prev = temp->prev;
    newnode->next = temp;

    temp->prev->next = newnode;
    temp->prev = newnode;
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
    newnode->prev = temp;

    temp->next->prev = newnode;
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
    head = head->next;

    if(head == NULL)
        tail = NULL;
    else
        head->prev = NULL;

    printf("\nDeleted node: %d", temp->data);

    free(temp);
}

/* Delete at End */
void delete_end()
{
    struct node *temp;

    if(tail == NULL)
    {
        printf("\nList is empty!");
        return;
    }

    temp = tail;
    tail = tail->prev;

    if(tail == NULL)
        head = NULL;
    else
        tail->next = NULL;

    printf("\nDeleted node: %d", temp->data);

    free(temp);
}

/* Delete Before Specific Position */
void delete_before()
{
    struct node *temp, *del;
    int pos;

    printf("\nEnter position before which to delete: ");
    scanf("%d", &pos);

    temp = getpos(pos);

    if(temp == NULL || temp->prev == NULL)
    {
        printf("\nInvalid position!");
        return;
    }

    del = temp->prev;

    if(del == head)
    {
        delete_begin();
        return;
    }

    del->prev->next = temp;
    temp->prev = del->prev;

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

    if(temp == NULL || temp->next == NULL)
    {
        printf("\nInvalid position!");
        return;
    }

    del = temp->next;

    if(del == tail)
    {
        delete_end();
        return;
    }

    temp->next = del->next;
    del->next->prev = temp;

    printf("\nDeleted node: %d", del->data);

    free(del);
}

/* Display in Forward Direction */
void display_forward()
{
    struct node *temp;

    if(head == NULL)
    {
        printf("\nList is empty!");
        return;
    }

    temp = head;

    printf("\nForward: NULL <-> ");

    while(temp != NULL)
    {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }

    printf("NULL");
}

/* Display in Backward Direction */
void display_backward()
{
    struct node *temp;

    if(tail == NULL)
    {
        printf("\nList is empty!");
        return;
    }

    temp = tail;

    printf("\nBackward: NULL <-> ");

    while(temp != NULL)
    {
        printf("%d <-> ", temp->data);
        temp = temp->prev;
    }

    printf("NULL");
}

/* Main Function */
void main()
{
    int ch;

    clrscr();

    do
    {
        printf("\n\n--- DOUBLY LINKED LIST MENU ---");
        printf("\n1. Create Linked List");
        printf("\n2. Insert at Beginning");
        printf("\n3. Insert Before Position");
        printf("\n4. Insert After Position");
        printf("\n5. Insert at End");
        printf("\n6. Delete at Beginning");
        printf("\n7. Delete Before Position");
        printf("\n8. Delete After Position");
        printf("\n9. Delete at End");
        printf("\n10. Display Forward");
        printf("\n11. Display Backward");
        printf("\n12. Exit");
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
                display_forward();
                break;

            case 11:
                display_backward();
                break;

            case 12:
                printf("\nExiting program...");
                break;

            default:
                printf("\nInvalid choice!");
        }

    }while(ch != 12);

    getch();
}