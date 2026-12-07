#include <stdio.h>
#include <conio.h>

#define MAX 50

/* Selection Sort */
void selection_sort()
{
    int a[MAX];
    int n, i, j, k, min, temp;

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
        min = i;

        for(j = i + 1; j < n; j++)
        {
            if(a[j] < a[min])
                min = j;
        }

        temp = a[i];
        a[i] = a[min];
        a[min] = temp;

        printf("\nPass %d: ", i + 1);

        for(k = 0; k < n; k++)
            printf("%d ", a[k]);
    }

    printf("\nSorted array: ");

    for(i = 0; i < n; i++)
        printf("%d ", a[i]);
}

/* Radix Sort */
void radix_sort()
{
    int a[MAX], output[MAX];
    int count[10];
    int n, i, max, digit, pass = 1;
    long exp;

    printf("\nEnter number of elements: ");
    scanf("%d", &n);

    if(n <= 0 || n > MAX)
    {
        printf("\nInvalid array size!");
        return;
    }

    printf("Enter non-negative array elements:\n");

    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    for(i = 0; i < n; i++)
    {
        if(a[i] < 0)
        {
            printf("\nNegative numbers not supported!");
            return;
        }
    }

    /* Find maximum element */
    max = a[0];

    for(i = 1; i < n; i++)
    {
        if(a[i] > max)
            max = a[i];
    }

    /* Sort according to each digit */
    for(exp = 1; max / exp > 0; exp = exp * 10)
    {
        for(i = 0; i < 10; i++)
            count[i] = 0;

        for(i = 0; i < n; i++)
        {
            digit = (a[i] / exp) % 10;
            count[digit]++;
        }

        for(i = 1; i < 10; i++)
        {
            count[i] = count[i] + count[i - 1];
        }

        for(i = n - 1; i >= 0; i--)
        {
            digit = (a[i] / exp) % 10;

            output[count[digit] - 1] = a[i];

            count[digit]--;
        }

        for(i = 0; i < n; i++)
            a[i] = output[i];

        printf("\nPass %d: ", pass);
        pass++;

        for(i = 0; i < n; i++)
            printf("%d ", a[i]);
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
        printf("\n1. Selection Sort");
        printf("\n2. Radix Sort");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                selection_sort();
                break;

            case 2:
                radix_sort();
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
