#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

#define MAX 5

int stack[MAX];
int top = -1;

/* Push Operation */
void push()
{
    int data;

    if(top == MAX - 1)
    {
        printf("\nStack Overflow!");
        return;
    }

    printf("\nEnter element to push: ");
    scanf("%d", &data);

    top++;
    stack[top] = data;

    printf("\nElement pushed successfully!");
}

/* Pop Operation */
void pop()
{
    if(top == -1)
    {
        printf("\nStack Underflow!");
        return;
    }

    printf("\nDeleted element: %d", stack[top]);
    top--;
}

/* Display Operation */
void display()
{
    int i;

    if(top == -1)
    {
        printf("\nStack is empty!");
        return;
    }

    printf("\nStack elements are:\n");

    for(i = top; i >= 0; i--)
    {
        printf("%d\n", stack[i]);
    }
}

/* Main Function */
void main()
{
    int ch;

    clrscr();

    do
    {
        printf("\n\n----- STACK MENU -----");
        printf("\n1. Push");
        printf("\n2. Pop");
        printf("\n3. Display");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                push();
                break;

            case 2:
                pop();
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
