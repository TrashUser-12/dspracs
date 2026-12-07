#include <stdio.h>
#include <conio.h>

#define MAX 10

int graph[MAX][MAX];
int visited[MAX];
int n;

/* Reset Visited Array */
void resetVisited()
{
    int i;

    for(i = 0; i < n; i++)
    {
        visited[i] = 0;
    }
}

/* Depth First Search */
void DFS(int vertex)
{
    int i;

    visited[vertex] = 1;

    printf("%d ", vertex + 1);

    for(i = 0; i < n; i++)
    {
        if(graph[vertex][i] == 1 &&
           visited[i] == 0)
        {
            DFS(i);
        }
    }
}

/* Breadth First Search */
void BFS(int start)
{
    int queue[MAX];
    int front, rear, vertex, i;

    front = 0;
    rear = 0;

    queue[rear] = start;
    visited[start] = 1;

    while(front <= rear)
    {
        vertex = queue[front++];

        printf("%d ", vertex + 1);

        for(i = 0; i < n; i++)
        {
            if(graph[vertex][i] == 1 &&
               visited[i] == 0)
            {
                queue[++rear] = i;
                visited[i] = 1;
            }
        }
    }
}

/* Main Function */
void main()
{
    int i, j, ch, start;

    clrscr();

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    if(n <= 0 || n > MAX)
    {
        printf("\nInvalid number of vertices!");
        getch();
        return;
    }

    printf("\nEnter adjacency matrix (0 or 1):\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &graph[i][j]);
        }
    }

    do
    {
        printf("\n\n----- GRAPH MENU -----");
        printf("\n1. DFS");
        printf("\n2. BFS");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        if(ch == 1 || ch == 2)
        {
            printf("\nEnter starting vertex (1 to %d): ",
                   n);
            scanf("%d", &start);

            if(start < 1 || start > n)
            {
                printf("\nInvalid starting vertex!");
                continue;
            }

            resetVisited();
        }

        switch(ch)
        {
            case 1:
                printf("\nDFS Traversal: ");
                DFS(start - 1);
                break;

            case 2:
                printf("\nBFS Traversal: ");
                BFS(start - 1);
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
