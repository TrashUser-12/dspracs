#include <stdio.h>
#include <conio.h>

#define MAX 10

int graph[MAX][MAX];
int active[MAX];

/* Insert Vertex */
void insert_vertex()
{
    int v, i;

    printf("\nEnter vertex number (1 to %d): ", MAX);
    scanf("%d", &v);

    if(v < 1 || v > MAX)
    {
        printf("\nInvalid vertex!");
        return;
    }

    v--;

    if(active[v] == 1)
    {
        printf("\nVertex already exists!");
        return;
    }

    active[v] = 1;

    for(i = 0; i < MAX; i++)
    {
        graph[v][i] = 0;
        graph[i][v] = 0;
    }

    printf("\nVertex inserted successfully!");
}

/* Insert Edge */
void insert_edge()
{
    int u, v;

    printf("\nEnter source vertex: ");
    scanf("%d", &u);

    printf("Enter destination vertex: ");
    scanf("%d", &v);

    if(u < 1 || u > MAX || v < 1 || v > MAX)
    {
        printf("\nInvalid vertices!");
        return;
    }

    u--;
    v--;

    if(active[u] == 0 || active[v] == 0)
    {
        printf("\nVertex does not exist!");
        return;
    }

    if(u == v)
    {
        printf("\nSelf-loop not allowed!");
        return;
    }

    if(graph[u][v] == 1)
    {
        printf("\nEdge already exists!");
        return;
    }

    graph[u][v] = 1;
    graph[v][u] = 1;

    printf("\nEdge inserted successfully!");
}

/* Delete Vertex */
void delete_vertex()
{
    int v, i;

    printf("\nEnter vertex to delete: ");
    scanf("%d", &v);

    if(v < 1 || v > MAX)
    {
        printf("\nInvalid vertex!");
        return;
    }

    v--;

    if(active[v] == 0)
    {
        printf("\nVertex does not exist!");
        return;
    }

    for(i = 0; i < MAX; i++)
    {
        graph[v][i] = 0;
        graph[i][v] = 0;
    }

    active[v] = 0;

    printf("\nVertex deleted successfully!");
}

/* Delete Edge */
void delete_edge()
{
    int u, v;

    printf("\nEnter source vertex: ");
    scanf("%d", &u);

    printf("Enter destination vertex: ");
    scanf("%d", &v);

    if(u < 1 || u > MAX || v < 1 || v > MAX)
    {
        printf("\nInvalid vertices!");
        return;
    }

    u--;
    v--;

    if(active[u] == 0 || active[v] == 0)
    {
        printf("\nVertex does not exist!");
        return;
    }

    if(graph[u][v] == 0)
    {
        printf("\nEdge does not exist!");
        return;
    }

    graph[u][v] = 0;
    graph[v][u] = 0;

    printf("\nEdge deleted successfully!");
}

/* Display Graph */
void display()
{
    int i, j, count = 0;

    for(i = 0; i < MAX; i++)
    {
        if(active[i] == 1)
            count++;
    }

    if(count == 0)
    {
        printf("\nGraph is empty!");
        return;
    }

    printf("\nAdjacency Matrix:\n\n");

    printf("   ");

    for(i = 0; i < MAX; i++)
    {
        if(active[i] == 1)
            printf("%3d", i + 1);
    }

    printf("\n");

    for(i = 0; i < MAX; i++)
    {
        if(active[i] == 1)
        {
            printf("%3d", i + 1);

            for(j = 0; j < MAX; j++)
            {
                if(active[j] == 1)
                    printf("%3d", graph[i][j]);
            }

            printf("\n");
        }
    }
}

/* Main Function */
void main()
{
    int ch, n, i, j;

    clrscr();

    printf("Enter initial number of vertices: ");
    scanf("%d", &n);

    if(n < 0 || n > MAX)
    {
        printf("\nInvalid number of vertices!");
        getch();
        return;
    }

    /* Initialize Graph */
    for(i = 0; i < MAX; i++)
    {
        active[i] = 0;

        for(j = 0; j < MAX; j++)
            graph[i][j] = 0;
    }

    for(i = 0; i < n; i++)
        active[i] = 1;

    do
    {
        printf("\n\n----- GRAPH MENU -----");
        printf("\n1. Insert Vertex");
        printf("\n2. Insert Edge");
        printf("\n3. Delete Vertex");
        printf("\n4. Delete Edge");
        printf("\n5. Display Graph");
        printf("\n6. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                insert_vertex();
                break;

            case 2:
                insert_edge();
                break;

            case 3:
                delete_vertex();
                break;

            case 4:
                delete_edge();
                break;

            case 5:
                display();
                break;

            case 6:
                printf("\nExiting program...");
                break;

            default:
                printf("\nInvalid choice!");
        }

    }while(ch != 6);

    getch();
}
