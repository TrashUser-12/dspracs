#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;

/* Copy Linked List */
void copy()
{
    struct node *temp, *newnode;
    struct node *head2 = NULL, *last = NULL;

    temp = head;

    while(temp != NULL)
    {
        newnode = (struct node *)malloc(sizeof(struct node));

        newnode->data = temp->data;
        newnode->next = NULL;

        if(head2 == NULL)
            head2 = newnode;
        else
            last->next = newnode;

        last = newnode;
        temp = temp->next;
    }

    printf("\nCopied Linked List: ");

    temp = head2;

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL");

    while(head2 != NULL)
    {
        temp = head2;
        head2 = head2->next;
        free(temp);
    }
}

/* Concatenate Two Linked Lists */
void concatenate()
{
    struct node *head2 = NULL;
    struct node *newnode, *temp, *last;
    int n, i;

    printf("\nEnter number of nodes in second list: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Invalid number of nodes!");
        return;
    }

    for(i = 0; i < n; i++)
    {
        newnode = (struct node *)malloc(sizeof(struct node));

        printf("Enter data: ");
        scanf("%d", &newnode->data);

        newnode->next = NULL;

        if(head2 == NULL)
            head2 = newnode;
        else
            last->next = newnode;

        last = newnode;
    }

    if(head == NULL)
        head = head2;
    else
    {
        temp = head;

        while(temp->next != NULL)
            temp = temp->next;

        temp->next = head2;
    }

    printf("\nConcatenated Linked List: ");

    temp = head;

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL");
}

/* Split Linked List */
void split()
{
    struct node *temp, *head2;
    int pos, i;

    if(head == NULL)
    {
        printf("List is empty!");
        return;
    }

    printf("\nEnter position after which to split: ");
    scanf("%d", &pos);

    if(pos <= 0)
    {
        printf("Invalid position!");
        return;
    }

    temp = head;

    for(i = 1; i < pos && temp != NULL; i++)
        temp = temp->next;

    if(temp == NULL || temp->next == NULL)
    {
        printf("Invalid position!");
        return;
    }

    head2 = temp->next;
    temp->next = NULL;

    printf("\nFirst Linked List: ");

    temp = head;

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL");

    printf("\nSecond Linked List: ");

    temp = head2;

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL");

    /* Release second list */
    while(head2 != NULL)
    {
        temp = head2;
        head2 = head2->next;
        free(temp);
    }
}

/* Reverse Linked List */
void reverse()
{
    struct node *prev, *current, *next;

    prev = NULL;
    current = head;

    while(current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    head = prev;

    printf("\nReversed Linked List: ");

    current = head;

    while(current != NULL)
    {
        printf("%d -> ", current->data);
        current = current->next;
    }

    printf("NULL");
}

/* Count Number of Nodes */
void count()
{
    struct node *temp;
    int c = 0;

    temp = head;

    while(temp != NULL)
    {
        c++;
        temp = temp->next;
    }

    printf("\nTotal number of nodes: %d", c);
}

/* Main Function */
void main()
{
    struct node *newnode, *temp;
    int n, i, ch;

    clrscr();

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Invalid number of nodes!");
        getch();
        return;
    }

    for(i = 0; i < n; i++)
    {
        newnode = (struct node *)malloc(sizeof(struct node));

        printf("Enter data: ");
        scanf("%d", &newnode->data);

        newnode->next = NULL;

        if(head == NULL)
        {
            head = newnode;
            temp = newnode;
        }
        else
        {
            temp->next = newnode;
            temp = newnode;
        }
    }

    printf("\nOriginal Linked List: ");

    temp = head;

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL");

    do
    {
        printf("\n\n----- LINKED LIST MENU -----");
        printf("\n1. Copy");
        printf("\n2. Concatenate");
        printf("\n3. Split");
        printf("\n4. Reverse");
        printf("\n5. Count Number of Nodes");
        printf("\n6. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                copy();
                break;

            case 2:
                concatenate();
                break;

            case 3:
                split();
                break;

            case 4:
                reverse();
                break;

            case 5:
                count();
                break;

            case 6:
                printf("Exiting program...");
                break;

            default:
                printf("Invalid choice!");
        }

    }while(ch != 6);

    getch();
}
