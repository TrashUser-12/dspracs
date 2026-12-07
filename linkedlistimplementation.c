#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;

/* Create Linked List */
void create()
{
    struct node *newnode, *temp;
    int n, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Invalid number of nodes!");
        return;
    }

    /* Delete existing list */
    while(head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }

    for(i = 1; i <= n; i++)
    {
        newnode = (struct node *)malloc(sizeof(struct node));

        if(newnode == NULL)
        {
            printf("Memory allocation failed!");
            return;
        }

        printf("Enter data for node %d: ", i);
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

    printf("Linked list created successfully!");
}

/* Insert at Beginning */
void insert_begin()
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("Memory allocation failed!");
        return;
    }

    printf("Enter data: ");
    scanf("%d", &newnode->data);

    newnode->next = head;
    head = newnode;

    printf("Node inserted successfully!");
}

/* Insert at End */
void insert_end()
{
    struct node *newnode, *temp;

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("Memory allocation failed!");
        return;
    }

    printf("Enter data: ");
    scanf("%d", &newnode->data);

    newnode->next = NULL;

    if(head == NULL)
    {
        head = newnode;
    }
    else
    {
        temp = head;

        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newnode;
    }

    printf("Node inserted successfully!");
}

/* Insert Before Specific Position */
void insert_before()
{
    struct node *newnode, *temp;
    int pos, i;

    if(head == NULL)
    {
        printf("List is empty!");
        return;
    }

    printf("Enter position before which to insert: ");
    scanf("%d", &pos);

    if(pos <= 0)
    {
        printf("Invalid position!");
        return;
    }

    if(pos == 1)
    {
        insert_begin();
        return;
    }

    temp = head;

    for(i = 1; i < pos - 1 && temp != NULL; i++)
    {
        temp = temp->next;
    }

    if(temp == NULL || temp->next == NULL)
    {
        printf("Invalid position!");
        return;
    }

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("Memory allocation failed!");
        return;
    }

    printf("Enter data: ");
    scanf("%d", &newnode->data);

    newnode->next = temp->next;
    temp->next = newnode;

    printf("Node inserted successfully!");
}

/* Insert After Specific Position */
void insert_after()
{
    struct node *newnode, *temp;
    int pos, i;

    if(head == NULL)
    {
        printf("List is empty!");
        return;
    }

    printf("Enter position after which to insert: ");
    scanf("%d", &pos);

    if(pos <= 0)
    {
        printf("Invalid position!");
        return;
    }

    temp = head;

    for(i = 1; i < pos && temp != NULL; i++)
    {
        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Invalid position!");
        return;
    }

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("Memory allocation failed!");
        return;
    }

    printf("Enter data: ");
    scanf("%d", &newnode->data);

    newnode->next = temp->next;
    temp->next = newnode;

    printf("Node inserted successfully!");
}

/* Delete at Beginning */
void delete_begin()
{
    struct node *temp;

    if(head == NULL)
    {
        printf("List is empty!");
        return;
    }

    temp = head;
    head = head->next;

    printf("Deleted node: %d", temp->data);
    free(temp);
}

/* Delete at End */
void delete_end()
{
    struct node *temp, *prev;

    if(head == NULL)
    {
        printf("List is empty!");
        return;
    }

    if(head->next == NULL)
    {
        delete_begin();
        return;
    }

    temp = head;

    while(temp->next != NULL)
    {
        prev = temp;
        temp = temp->next;
    }

    prev->next = NULL;

    printf("Deleted node: %d", temp->data);
    free(temp);
}

/* Delete Before Specific Position */
void delete_before()
{
    struct node *temp, *del;
    int pos, i;

    if(head == NULL)
    {
        printf("List is empty!");
        return;
    }

    printf("Enter position before which to delete: ");
    scanf("%d", &pos);

    if(pos <= 1)
    {
        printf("Invalid position!");
        return;
    }

    if(pos == 2)
    {
        if(head->next == NULL)
        {
            printf("Invalid position!");
            return;
        }

        delete_begin();
        return;
    }

    temp = head;

    for(i = 1; i < pos - 2 && temp != NULL; i++)
    {
        temp = temp->next;
    }

    if(temp == NULL || temp->next == NULL ||
       temp->next->next == NULL)
    {
        printf("Invalid position!");
        return;
    }

    del = temp->next;
    temp->next = del->next;

    printf("Deleted node: %d", del->data);
    free(del);
}

/* Delete After Specific Position */
void delete_after()
{
    struct node *temp, *del;
    int pos, i;

    if(head == NULL)
    {
        printf("List is empty!");
        return;
    }

    printf("Enter position after which to delete: ");
    scanf("%d", &pos);

    if(pos <= 0)
    {
        printf("Invalid position!");
        return;
    }

    temp = head;

    for(i = 1; i < pos && temp != NULL; i++)
    {
        temp = temp->next;
    }

    if(temp == NULL || temp->next == NULL)
    {
        printf("Invalid position or no node after it!");
        return;
    }

    del = temp->next;
    temp->next = del->next;

    printf("Deleted node: %d", del->data);
    free(del);
}

/* Display Linked List */
void display()
{
    struct node *temp;

    if(head == NULL)
    {
        printf("List is empty!");
        return;
    }

    temp = head;

    printf("Linked List: ");

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL");
}

/* Main Function */
void main()
{
    int ch;

    clrscr();

    do
    {
        printf("\n\n----- LINKED LIST MENU -----");
        printf("\n1. Create Linked List");
        printf("\n2. Insert at Beginning");
        printf("\n3. Insert Before Position");
        printf("\n4. Insert After Position");
        printf("\n5. Insert at End");
        printf("\n6. Delete at Beginning");
        printf("\n7. Delete Before Position");
        printf("\n8. Delete After Position");
        printf("\n9. Delete at End");
        printf("\n10. Display");
        printf("\n11. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                create();
                break;

            case 2:
                insert_begin();
                break;

            case 3:
                insert_before();
                break;

            case 4:
                insert_after();
                break;

            case 5:
                insert_end();
                break;

            case 6:
                delete_begin();
                break;

            case 7:
                delete_before();
                break;

            case 8:
                delete_after();
                break;

            case 9:
                delete_end();
                break;

            case 10:
                display();
                break;

            case 11:
                printf("Exiting program...");
                break;

            default:
                printf("Invalid choice!");
        }

    }while(ch != 11);

    getch();
}
