#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *front = NULL;
struct node *rear = NULL;

/* Enqueue Operation */
void enqueue()
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("\nQueue Overflow!");
        return;
    }

    printf("\nEnter element to insert: ");
    scanf("%d", &newnode->data);

    newnode->next = NULL;

    if(front == NULL)
    {
        front = newnode;
        rear = newnode;
    }
    else
    {
        rear->next = newnode;
        rear = newnode;
    }

    printf("\nElement inserted successfully!");
}

/* Dequeue Operation */
void dequeue()
{
    struct node *temp;

    if(front == NULL)
    {
        printf("\nQueue Underflow!");
        return;
    }

    temp = front;

    printf("\nDeleted element: %d", temp->data);

    front = front->next;

    if(front == NULL)
        rear = NULL;

    free(temp);
}

/* Display Operation */
void display()
{
    struct node *temp;

    if(front == NULL)
    {
        printf("\nQueue is empty!");
        return;
    }

    temp = front;

    printf("\nQueue elements are: ");

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);

        temp = temp->next;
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
        printf("\n\n----- QUEUE MENU -----");
        printf("\n1. Enqueue");
        printf("\n2. Dequeue");
        printf("\n3. Display");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                enqueue();
                break;

            case 2:
                dequeue();
                break;

            case 3:
                display();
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