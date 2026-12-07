#include <stdio.h>
#include <conio.h>

#define MAX 5

struct element
{
    int data;
    int priority;
};

struct element queue[MAX];
int rear = -1;

/* Enqueue Operation */
void enqueue()
{
    int data, p, i;

    if(rear == MAX - 1)
    {
        printf("\nQueue Overflow!");
        return;
    }

    printf("\nEnter element: ");
    scanf("%d", &data);

    printf("Enter priority: ");
    scanf("%d", &p);

    i = rear;

    while(i >= 0 && queue[i].priority > p)
    {
        queue[i + 1] = queue[i];
        i--;
    }

    queue[i + 1].data = data;
    queue[i + 1].priority = p;

    rear++;

    printf("\nElement inserted successfully!");
}

/* Dequeue Operation */
void dequeue()
{
    int i;

    if(rear == -1)
    {
        printf("\nQueue Underflow!");
        return;
    }

    printf("\nDeleted element: %d", queue[0].data);

    for(i = 0; i < rear; i++)
    {
        queue[i] = queue[i + 1];
    }

    rear--;
}

/* Display Operation */
void display()
{
    int i;

    if(rear == -1)
    {
        printf("\nQueue is empty!");
        return;
    }

    printf("\nData\tPriority\n");

    for(i = 0; i <= rear; i++)
    {
        printf("%d\t%d\n", queue[i].data,
                         queue[i].priority);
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
