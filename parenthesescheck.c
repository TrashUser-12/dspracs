#include <stdio.h>
#include <conio.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

/* Parenthesis Checker */
void check(char exp[])
{
    int i;
    char ch, temp;

    top = -1;

    for(i = 0; exp[i] != '\0'; i++)
    {
        ch = exp[i];

        if(ch == '(' || ch == '[' || ch == '{')
        {
            stack[++top] = ch;
        }
        else if(ch == ')' || ch == ']' || ch == '}')
        {
            if(top == -1)
            {
                printf("\nParentheses are not balanced!");
                return;
            }

            temp = stack[top--];

            if((ch == ')' && temp != '(') ||
               (ch == ']' && temp != '[') ||
               (ch == '}' && temp != '{'))
            {
                printf("\nParentheses are not balanced!");
                return;
            }
        }
    }

    if(top == -1)
        printf("\nParentheses are balanced!");
    else
        printf("\nParentheses are not balanced!");
}

/* Main Function */
void main()
{
    char exp[MAX];

    clrscr();

    printf("Enter an expression: ");
    scanf("%99s", exp);

    check(exp);

    getch();
}
