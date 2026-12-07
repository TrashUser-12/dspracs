#include <stdio.h>
#include <conio.h>

#define MAX 5

int queue[MAX];
int front = -1, rear = -1;

/* Enqueue Operation */
void enqueue()
{
    int data;

    if((rear + 1) % MAX == front)
    {
        printf("\nQueue Overflow!");
        return;
    }

    printf("\nEnter element to insert: ");
    scanf("%d", &data);

    if(front == -1)
        front = 0;

    rear = (rear + 1) % MAX;
    queue[rear] = data;

    printf("\nElement inserted successfully!");
}

/* Dequeue Operation */
void dequeue()
{
    if(front == -1)
    {
        printf("\nQueue Underflow!");
        return;
    }

    printf("\nDeleted element: %d", queue[front]);

    if(front == rear)
    {
        front = -1;
        rear = -1;
    }
    else
    {
        front = (front + 1) % MAX;
    }
}

/* Display Operation */
void display()
{
    int i;

    if(front == -1)
    {
        printf("\nQueue is empty!");
        return;
    }

    printf("\nQueue elements are: ");

    i = front;

    while(i != rear)
    {
        printf("%d ", queue[i]);
        i = (i + 1) % MAX;
    }

    printf("%d", queue[rear]);
}

/* Main Function */
void main()
{
    int ch;

    clrscr();

    do
    {
        printf("\n\n----- CIRCULAR QUEUE MENU -----");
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
