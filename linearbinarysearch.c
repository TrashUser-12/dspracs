/* EXPERIMENT 10: LINEAR SEARCH AND BINARY SEARCH */
#include <stdio.h>
#define MAX 50

int linearSearch(int a[], int n, int key)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (a[i] == key)
            return i;
    }
    return -1;
}

int binarySearch(int a[], int n, int key)
{
    int low, high, mid;
    low = 0;
    high = n - 1;
    while (low <= high)
    {
        mid = (low + high) / 2;
        if (a[mid] == key)
            return mid;
        else if (key < a[mid])
            high = mid - 1;
        else
            low = mid + 1;
    }
    return -1;
}

int main(void)
{
    int a[MAX], n, i, choice, key, position;

    printf("Enter number of elements (1 to %d): ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX)
    {
        printf("Invalid size.\n");
        return 0;
    }

    printf("Enter elements in ascending order: ");
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);

    do
    {
        printf("\n--- SEARCH MENU ---\n");
        printf("1. Linear Search\n2. Binary Search\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1 || choice == 2)
        {
            printf("Enter value to search: ");
            scanf("%d", &key);

            if (choice == 1)
                position = linearSearch(a, n, key);
            else
                position = binarySearch(a, n, key);

            if (position == -1)
                printf("Value not found.\n");
            else
                printf("Value found at position %d.\n", position + 1);
        }
        else if (choice == 3)
            printf("Exiting...\n");
        else
            printf("Invalid choice.\n");

    } while (choice != 3);

    return 0;
}
