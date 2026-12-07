#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

#define SIZE 11

struct node
{
    int data;
    struct node *next;
};

/* Linear Probing */
void linear_probing()
{
    int table[SIZE];
    int n, key, index, i, j, pos;

    for(i = 0; i < SIZE; i++)
        table[i] = -1;

    printf("\nEnter number of keys: ");
    scanf("%d", &n);

    if(n <= 0 || n > SIZE)
    {
        printf("\nInvalid number of keys!");
        return;
    }

    for(i = 0; i < n; i++)
    {
        printf("Enter key: ");
        scanf("%d", &key);

        if(key < 0)
        {
            printf("\nEnter non-negative keys only!");
            return;
        }

        index = key % SIZE;

        for(j = 0; j < SIZE; j++)
        {
            pos = (index + j) % SIZE;

            if(table[pos] == -1)
            {
                table[pos] = key;
                break;
            }
        }

        if(j == SIZE)
            printf("\nHash table is full!");
    }

    printf("\nLinear Probing Hash Table:\n");
    printf("Index\tKey\n");

    for(i = 0; i < SIZE; i++)
    {
        if(table[i] == -1)
            printf("%d\tEmpty\n", i);
        else
            printf("%d\t%d\n", i, table[i]);
    }
}

/* Quadratic Probing */
void quadratic_probing()
{
    int table[SIZE];
    int n, key, index, i, j, pos;

    for(i = 0; i < SIZE; i++)
        table[i] = -1;

    printf("\nEnter number of keys: ");
    scanf("%d", &n);

    if(n <= 0 || n > SIZE)
    {
        printf("\nInvalid number of keys!");
        return;
    }

    for(i = 0; i < n; i++)
    {
        printf("Enter key: ");
        scanf("%d", &key);

        if(key < 0)
        {
            printf("\nEnter non-negative keys only!");
            return;
        }

        index = key % SIZE;

        for(j = 0; j < SIZE; j++)
        {
            pos = (index + j * j) % SIZE;

            if(table[pos] == -1)
            {
                table[pos] = key;
                break;
            }
        }

        if(j == SIZE)
            printf("\nUnable to insert key %d\n", key);
    }

    printf("\nQuadratic Probing Hash Table:\n");
    printf("Index\tKey\n");

    for(i = 0; i < SIZE; i++)
    {
        if(table[i] == -1)
            printf("%d\tEmpty\n", i);
        else
            printf("%d\t%d\n", i, table[i]);
    }
}

/* Double Hashing */
void double_hashing()
{
    int table[SIZE];
    int n, key, h1, h2, i, j, pos;

    for(i = 0; i < SIZE; i++)
        table[i] = -1;

    printf("\nEnter number of keys: ");
    scanf("%d", &n);

    if(n <= 0 || n > SIZE)
    {
        printf("\nInvalid number of keys!");
        return;
    }

    for(i = 0; i < n; i++)
    {
        printf("Enter key: ");
        scanf("%d", &key);

        if(key < 0)
        {
            printf("\nEnter non-negative keys only!");
            return;
        }

        h1 = key % SIZE;
        h2 = 7 - (key % 7);

        for(j = 0; j < SIZE; j++)
        {
            pos = (h1 + j * h2) % SIZE;

            if(table[pos] == -1)
            {
                table[pos] = key;
                break;
            }
        }

        if(j == SIZE)
            printf("\nHash table is full!");
    }

    printf("\nDouble Hashing Table:\n");
    printf("Index\tKey\n");

    for(i = 0; i < SIZE; i++)
    {
        if(table[i] == -1)
            printf("%d\tEmpty\n", i);
        else
            printf("%d\t%d\n", i, table[i]);
    }
}

/* Separate Chaining */
void chaining()
{
    struct node *table[SIZE];
    struct node *newnode, *temp;
    int n, key, index, i;

    for(i = 0; i < SIZE; i++)
        table[i] = NULL;

    printf("\nEnter number of keys: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("\nInvalid number of keys!");
        return;
    }

    for(i = 0; i < n; i++)
    {
        printf("Enter key: ");
        scanf("%d", &key);

        if(key < 0)
        {
            printf("\nInvalid key! Skipping key.");
            continue;
        }

        index = key % SIZE;

        newnode = (struct node *)malloc(sizeof(struct node));

        if(newnode == NULL)
        {
            printf("\nMemory allocation failed!");
            break;
        }

        newnode->data = key;
        newnode->next = NULL;

        if(table[index] == NULL)
        {
            table[index] = newnode;
        }
        else
        {
            temp = table[index];

            while(temp->next != NULL)
                temp = temp->next;

            temp->next = newnode;
        }
    }

    printf("\nSeparate Chaining Hash Table:\n");

    for(i = 0; i < SIZE; i++)
    {
        printf("%d: ", i);

        temp = table[i];

        while(temp != NULL)
        {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }

        printf("NULL\n");
    }

    /* Release allocated memory */
    for(i = 0; i < SIZE; i++)
    {
        while(table[i] != NULL)
        {
            temp = table[i];
            table[i] = table[i]->next;
            free(temp);
        }
    }
}

/* Main Function */
void main()
{
    int ch;

    clrscr();

    do
    {
        printf("\n\n----- HASHING MENU -----");
        printf("\n1. Linear Probing");
        printf("\n2. Quadratic Probing");
        printf("\n3. Double Hashing");
        printf("\n4. Separate Chaining");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                linear_probing();
                break;

            case 2:
                quadratic_probing();
                break;

            case 3:
                double_hashing();
                break;

            case 4:
                chaining();
                break;

            case 5:
                printf("\nExiting program...");
                break;

            default:
                printf("\nInvalid choice!");
        }

    }while(ch != 5);

    getch();
}
