#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct node
{
    int coeff, exp;
    struct node *next;
};

/* Insert a term into polynomial */
void insert(struct node **head, int c, int e)
{
    struct node *newnode, *temp;

    if(c == 0)
        return;

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("\nMemory allocation failed!");
        exit(1);
    }

    newnode->coeff = c;
    newnode->exp = e;
    newnode->next = NULL;

    if(*head == NULL)
        *head = newnode;
    else
    {
        temp = *head;

        while(temp->next != NULL)
            temp = temp->next;

        temp->next = newnode;
    }
}

/* Create Polynomial */
struct node *create()
{
    struct node *head = NULL;
    int n, i, c, e;

    printf("\nEnter number of terms: ");
    scanf("%d", &n);

    printf("Enter terms in descending order of exponent:\n");

    for(i = 0; i < n; i++)
    {
        printf("Enter coefficient and exponent: ");
        scanf("%d%d", &c, &e);

        insert(&head, c, e);
    }

    return head;
}

/* Display Polynomial */
void display(struct node *head)
{
    struct node *temp;

    temp = head;

    if(temp == NULL)
    {
        printf("0");
        return;
    }

    while(temp != NULL)
    {
        if(temp != head && temp->coeff > 0)
            printf(" + ");

        if(temp->exp == 0)
            printf("%d", temp->coeff);
        else if(temp->exp == 1)
            printf("%dx", temp->coeff);
        else
            printf("%dx^%d", temp->coeff, temp->exp);

        temp = temp->next;
    }
}

/* Addition of Polynomials */
void add(struct node *p, struct node *q)
{
    struct node *result = NULL, *temp;

    while(p != NULL && q != NULL)
    {
        if(p->exp == q->exp)
        {
            insert(&result, p->coeff + q->coeff, p->exp);
            p = p->next;
            q = q->next;
        }
        else if(p->exp > q->exp)
        {
            insert(&result, p->coeff, p->exp);
            p = p->next;
        }
        else
        {
            insert(&result, q->coeff, q->exp);
            q = q->next;
        }
    }

    while(p != NULL)
    {
        insert(&result, p->coeff, p->exp);
        p = p->next;
    }

    while(q != NULL)
    {
        insert(&result, q->coeff, q->exp);
        q = q->next;
    }

    printf("\nAddition: ");
    display(result);

    while(result != NULL)
    {
        temp = result;
        result = result->next;
        free(temp);
    }
}

/* Subtraction of Polynomials */
void subtract(struct node *p, struct node *q)
{
    struct node *result = NULL, *temp;

    while(p != NULL && q != NULL)
    {
        if(p->exp == q->exp)
        {
            insert(&result, p->coeff - q->coeff, p->exp);
            p = p->next;
            q = q->next;
        }
        else if(p->exp > q->exp)
        {
            insert(&result, p->coeff, p->exp);
            p = p->next;
        }
        else
        {
            insert(&result, -q->coeff, q->exp);
            q = q->next;
        }
    }

    while(p != NULL)
    {
        insert(&result, p->coeff, p->exp);
        p = p->next;
    }

    while(q != NULL)
    {
        insert(&result, -q->coeff, q->exp);
        q = q->next;
    }

    printf("\nSubtraction: ");
    display(result);

    while(result != NULL)
    {
        temp = result;
        result = result->next;
        free(temp);
    }
}

/* Main Function */
void main()
{
    struct node *p, *q;
    int ch;

    clrscr();

    printf("Enter First Polynomial:");
    p = create();

    printf("\nEnter Second Polynomial:");
    q = create();

    printf("\nFirst Polynomial: ");
    display(p);

    printf("\nSecond Polynomial: ");
    display(q);

    do
    {
        printf("\n\n----- POLYNOMIAL MENU -----");
        printf("\n1. Addition");
        printf("\n2. Subtraction");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                add(p, q);
                break;

            case 2:
                subtract(p, q);
                break;

            case 3:
                printf("Exiting program...");
                break;

            default:
                printf("Invalid choice!");
        }

    }while(ch != 3);

    getch();
}
