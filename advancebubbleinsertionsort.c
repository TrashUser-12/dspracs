#include <stdio.h>
#include <conio.h>

#define MAX 50

/* Advanced Bubble Sort */
void bubble_sort()
{
    int a[MAX];
    int n, i, j, k, temp, flag;

    printf("\nEnter number of elements: ");
    scanf("%d", &n);

    if(n <= 0 || n > MAX)
    {
        printf("\nInvalid array size!");
        return;
    }

    printf("Enter array elements:\n");

    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    for(i = 0; i < n - 1; i++)
    {
        flag = 0;

        for(j = 0; j < n - i - 1; j++)
        {
            if(a[j] > a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;

                flag = 1;
            }
        }

        printf("\nPass %d: ", i + 1);

        for(k = 0; k < n; k++)
            printf("%d ", a[k]);

        if(flag == 0)
        {
            printf("\nNo swapping required.");
            break;
        }
    }

    printf("\nSorted array: ");

    for(i = 0; i < n; i++)
        printf("%d ", a[i]);
}

/* Insertion Sort */
void insertion_sort()
{
    int a[MAX];
    int n, i, j, k, key;

    printf("\nEnter number of elements: ");
    scanf("%d", &n);

    if(n <= 0 || n > MAX)
    {
        printf("\nInvalid array size!");
        return;
    }

    printf("Enter array elements:\n");

    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    for(i = 1; i < n; i++)
    {
        key = a[i];
        j = i - 1;

        while(j >= 0 && a[j] > key)
        {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = key;

        printf("\nPass %d: ", i);

        for(k = 0; k < n; k++)
            printf("%d ", a[k]);
    }

    printf("\nSorted array: ");

    for(i = 0; i < n; i++)
        printf("%d ", a[i]);
}

/* Main Function */
void main()
{
    int ch;

    clrscr();

    do
    {
        printf("\n\n----- SORTING MENU -----");
        printf("\n1. Advanced Bubble Sort");
        printf("\n2. Insertion Sort");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                bubble_sort();
                break;

            case 2:
                insertion_sort();
                break;

            case 3:
                printf("\nExiting program...");
                break;

            default:
                printf("\nInvalid choice!");
        }

    }while(ch != 3);

    getch();
}
