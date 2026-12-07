#include <stdio.h>
#include <conio.h>

#define MAX 50
#define BLOCK 3

/* Index Sequential Search */
void index_search(int a[], int n, int key)
{
    int index[MAX], pos[MAX];
    int i, j, count = 0;
    int start, end;

    /* Create Index Table */
    for(i = 0; i < n; i = i + BLOCK)
    {
        index[count] = a[i];
        pos[count] = i;
        count++;
    }

    printf("\nIndex Table:");
    printf("\nValue\tPosition\n");

    for(i = 0; i < count; i++)
    {
        printf("%d\t%d\n", index[i], pos[i] + 1);
    }

    if(key < a[0] || key > a[n - 1])
    {
        printf("\nElement not found!");
        return;
    }

    /* Find Appropriate Block */
    for(i = 0; i < count; i++)
    {
        if(key < index[i])
            break;
    }

    start = pos[i - 1];

    if(i == count)
        end = n - 1;
    else
        end = pos[i] - 1;

    /* Sequential Search within Block */
    for(j = start; j <= end; j++)
    {
        if(a[j] == key)
        {
            printf("\nElement found at position %d", j + 1);
            return;
        }
    }

    printf("\nElement not found!");
}

/* Fibonacci Search */
void fibonacci_search(int a[], int n, int key)
{
    int fib2 = 0;
    int fib1 = 1;
    int fib = fib1 + fib2;
    int offset = -1;
    int i;

    /* Find Smallest Fibonacci Number >= n */
    while(fib < n)
    {
        fib2 = fib1;
        fib1 = fib;
        fib = fib1 + fib2;
    }

    while(fib > 1)
    {
        i = offset + fib2;

        if(i >= n)
            i = n - 1;

        if(a[i] < key)
        {
            fib = fib1;
            fib1 = fib2;
            fib2 = fib - fib1;

            offset = i;
        }
        else if(a[i] > key)
        {
            fib = fib2;
            fib1 = fib1 - fib2;
            fib2 = fib - fib1;
        }
        else
        {
            printf("\nElement found at position %d", i + 1);
            return;
        }
    }

    /* Check Remaining Element */
    if(fib1 && offset + 1 < n)
    {
        if(a[offset + 1] == key)
        {
            printf("\nElement found at position %d",
                   offset + 2);
            return;
        }
    }

    printf("\nElement not found!");
}

/* Binary Search */
void binary_search(int a[], int n, int key)
{
    int low, high, mid;

    low = 0;
    high = n - 1;

    while(low <= high)
    {
        mid = (low + high) / 2;

        if(a[mid] == key)
        {
            printf("\nElement found at position %d", mid + 1);
            return;
        }
        else if(key < a[mid])
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }

    printf("\nElement not found!");
}

/* Main Function */
void main()
{
    int a[MAX];
    int n, i, key, ch;

    clrscr();

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if(n <= 0 || n > MAX)
    {
        printf("\nInvalid array size!");
        getch();
        return;
    }

    printf("\nEnter elements in ascending order:\n");

    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    /* Check Whether Array is Sorted */
    for(i = 1; i < n; i++)
    {
        if(a[i] < a[i - 1])
        {
            printf("\nArray is not sorted!");
            getch();
            return;
        }
    }

    do
    {
        printf("\n\n----- SEARCHING MENU -----");
        printf("\n1. Index Sequential Search");
        printf("\n2. Fibonacci Search");
        printf("\n3. Binary Search");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        if(ch >= 1 && ch <= 3)
        {
            printf("\nEnter element to search: ");
            scanf("%d", &key);
        }

        switch(ch)
        {
            case 1:
                index_search(a, n, key);
                break;

            case 2:
                fibonacci_search(a, n, key);
                break;

            case 3:
                binary_search(a, n, key);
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
