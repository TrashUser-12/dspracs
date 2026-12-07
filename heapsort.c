#include <stdio.h>
#include <conio.h>

#define MAX 50

/* Heapify Function */
void heapify(int a[], int n, int i)
{
    int largest, left, right, temp;

    largest = i;
    left = 2 * i + 1;
    right = 2 * i + 2;

    if(left < n && a[left] > a[largest])
        largest = left;

    if(right < n && a[right] > a[largest])
        largest = right;

    if(largest != i)
    {
        temp = a[i];
        a[i] = a[largest];
        a[largest] = temp;

        heapify(a, n, largest);
    }
}

/* Heap Creation */
void create_heap()
{
    int a[MAX];
    int n, i, j, pass = 1;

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

    /* Construct Max Heap */
    for(i = n / 2 - 1; i >= 0; i--)
    {
        heapify(a, n, i);

        printf("\nHeap Creation Pass %d: ", pass++);

        for(j = 0; j < n; j++)
            printf("%d ", a[j]);
    }

    printf("\nMax Heap: ");

    for(i = 0; i < n; i++)
        printf("%d ", a[i]);
}

/* Heap Sort */
void heap_sort()
{
    int a[MAX];
    int n, i, j, temp, pass = 1;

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

    /* Construct Max Heap */
    for(i = n / 2 - 1; i >= 0; i--)
    {
        heapify(a, n, i);
    }

    printf("\nMax Heap: ");

    for(i = 0; i < n; i++)
        printf("%d ", a[i]);

    /* Perform Heap Sort */
    for(i = n - 1; i > 0; i--)
    {
        temp = a[0];
        a[0] = a[i];
        a[i] = temp;

        heapify(a, i, 0);

        printf("\nPass %d: ", pass++);

        for(j = 0; j < n; j++)
            printf("%d ", a[j]);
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
        printf("\n\n----- HEAP MENU -----");
        printf("\n1. Create Max Heap");
        printf("\n2. Heap Sort");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                create_heap();
                break;

            case 2:
                heap_sort();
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
