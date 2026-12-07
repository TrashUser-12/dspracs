#include <stdio.h>
#include <conio.h>

#define MAX 5

int deque[MAX];
int front = -1, rear = -1;

/* Insert at Front */
void insert_front()
{
    int data;

    if((rear + 1) % MAX == front)
    {
        printf("\nDeque Overflow!");
        return;
    }

    printf("\nEnter element to insert: ");
    scanf("%d", &data);

    if(front == -1)
    {
        front = 0;
        rear = 0;
    }
    else
    {
        front = (front - 1 + MAX) % MAX;
    }

    deque[front] = data;

    printf("\nElement inserted successfully!");
}

/* Insert at Rear */
void insert_rear()
{
    int data;

    if((rear + 1) % MAX == front)
    {
        printf("\nDeque Overflow!");
        return;
    }

    printf("\nEnter element to insert: ");
    scanf("%d", &data);

    if(front == -1)
    {
        front = 0;
        rear = 0;
    }
    else
    {
        rear = (rear + 1) % MAX;
    }

    deque[rear] = data;

    printf("\nElement inserted successfully!");
}

/* Delete from Front */
void delete_front()
{
    if(front == -1)
    {
        printf("\nDeque Underflow!");
        return;
    }

    printf("\nDeleted element: %d", deque[front]);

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

/* Delete from Rear */
void delete_rear()
{
    if(front == -1)
    {
        printf("\nDeque Underflow!");
        return;
    }

    printf("\nDeleted element: %d", deque[rear]);

    if(front == rear)
    {
        front = -1;
        rear = -1;
    }
    else
    {
        rear = (rear - 1 + MAX) % MAX;
    }
}

/* Display Operation */
void display()
{
    int i;

    if(front == -1)
    {
        printf("\nDeque is empty!");
        return;
    }

    printf("\nDeque elements are: ");

    i = front;

    while(i != rear)
    {
        printf("%d ", deque[i]);
        i = (i + 1) % MAX;
    }

    printf("%d", deque[rear]);
}

/* Main Function */
void main()
{
    int ch;

    clrscr();

    do
    {
        printf("\n\n----- DEQUE MENU -----");
        printf("\n1. Insert at Front");
        printf("\n2. Insert at Rear");
        printf("\n3. Delete from Front");
        printf("\n4. Delete from Rear");
        printf("\n5. Display");
        printf("\n6. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                insert_front();
                break;

            case 2:
                insert_rear();
                break;

            case 3:
                delete_front();
                break;

            case 4:
                delete_rear();
                break;

            case 5:
                display();
                break;

            case 6:
                printf("\nExiting program...");
                break;

            default:
                printf("\nInvalid choice!");
        }

    }while(ch != 6);

    getch();
}
