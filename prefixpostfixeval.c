#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

/* Prefix Evaluation */
void prefix()
{
    char exp[MAX], ch;
    int stack[MAX];
    int top = -1;
    int i, a, b, result;

    printf("\nEnter Prefix Expression: ");
    scanf("%99s", exp);

    for(i = strlen(exp) - 1; i >= 0; i--)
    {
        ch = exp[i];

        if(isdigit(ch))
        {
            stack[++top] = ch - '0';
        }
        else
        {
            if(top < 1)
            {
                printf("\nInvalid expression!");
                return;
            }

            a = stack[top--];
            b = stack[top--];

            switch(ch)
            {
                case '+':
                    result = a + b;
                    break;

                case '-':
                    result = a - b;
                    break;

                case '*':
                    result = a * b;
                    break;

                case '/':
                    if(b == 0)
                    {
                        printf("\nDivision by zero!");
                        return;
                    }

                    result = a / b;
                    break;

                case '%':
                    if(b == 0)
                    {
                        printf("\nModulo by zero!");
                        return;
                    }

                    result = a % b;
                    break;

                default:
                    printf("\nInvalid operator!");
                    return;
            }

            stack[++top] = result;
        }
    }

    if(top == 0)
        printf("\nPrefix Evaluation Result: %d", stack[top]);
    else
        printf("\nInvalid expression!");
}

/* Postfix Evaluation */
void postfix()
{
    char exp[MAX], ch;
    int stack[MAX];
    int top = -1;
    int i, a, b, result;

    printf("\nEnter Postfix Expression: ");
    scanf("%99s", exp);

    for(i = 0; exp[i] != '\0'; i++)
    {
        ch = exp[i];

        if(isdigit(ch))
        {
            stack[++top] = ch - '0';
        }
        else
        {
            if(top < 1)
            {
                printf("\nInvalid expression!");
                return;
            }

            b = stack[top--];
            a = stack[top--];

            switch(ch)
            {
                case '+':
                    result = a + b;
                    break;

                case '-':
                    result = a - b;
                    break;

                case '*':
                    result = a * b;
                    break;

                case '/':
                    if(b == 0)
                    {
                        printf("\nDivision by zero!");
                        return;
                    }

                    result = a / b;
                    break;

                case '%':
                    if(b == 0)
                    {
                        printf("\nModulo by zero!");
                        return;
                    }

                    result = a % b;
                    break;

                default:
                    printf("\nInvalid operator!");
                    return;
            }

            stack[++top] = result;
        }
    }

    if(top == 0)
        printf("\nPostfix Evaluation Result: %d", stack[top]);
    else
        printf("\nInvalid expression!");
}

/* Main Function */
void main()
{
    int ch;

    clrscr();

    do
    {
        printf("\n\n----- EVALUATION MENU -----");
        printf("\n1. Prefix Evaluation");
        printf("\n2. Postfix Evaluation");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                prefix();
                break;

            case 2:
                postfix();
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
