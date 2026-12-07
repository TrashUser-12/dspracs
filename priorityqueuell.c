#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct node
{
    int data;
    int priority;
    struct node *next;
};

struct node *front = NULL;

/* Enqueue Operation */
void enqueue()
{
    struct node *newnode, *temp;

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("\nMemory allocation failed!");
        return;
    }

    printf("\nEnter element: ");
    scanf("%d", &newnode->data);

    printf("Enter priority: ");
    scanf("%d", &newnode->priority);

    newnode->next = NULL;

    if(front == NULL ||
       newnode->priority < front->priority)
    {
        newnode->next = front;
        front = newnode;
    }
    else
    {
        temp = front;

        while(temp->next != NULL &&
              temp->next->priority <= newnode->priority)
        {
            temp = temp->next;
        }

        newnode->next = temp->next;
        temp->next = newnode;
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

    printf("\nData\tPriority\n");

    while(temp != NULL)
    {
        printf("%d\t%d\n", temp->data,
                         temp->priority);

        temp = temp->next;
    }
}

/* Main Function */
void main()
{
    int ch;

    clrscr();

    do
    {
        printf("\n\n----- PRIORITY QUEUE MENU -----");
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
