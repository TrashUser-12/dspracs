#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

/* Return Operator Precedence */
int precedence(char ch)
{
    switch(ch)
    {
        case '^':
            return 3;

        case '*':
        case '/':
        case '%':
            return 2;

        case '+':
        case '-':
            return 1;

        default:
            return 0;
    }
}

/* Infix to Prefix Conversion */
void convert(char infix[], char prefix[])
{
    char ch, temp;
    int i, j = 0, len;

    top = -1;
    len = strlen(infix);

    for(i = len - 1; i >= 0; i--)
    {
        ch = infix[i];

        if(isalnum(ch))
        {
            prefix[j++] = ch;
        }
        else if(ch == ')')
        {
            stack[++top] = ch;
        }
        else if(ch == '(')
        {
            while(top != -1 && stack[top] != ')')
            {
                prefix[j++] = stack[top--];
            }

            if(top == -1)
            {
                printf("\nInvalid expression!");
                prefix[0] = '\0';
                return;
            }

            top--;
        }
        else if(precedence(ch) != 0)
        {
            while(top != -1 && stack[top] != ')' &&
                 (precedence(stack[top]) > precedence(ch) ||
                 (precedence(stack[top]) == precedence(ch)
                  && ch == '^')))
            {
                prefix[j++] = stack[top--];
            }

            stack[++top] = ch;
        }
        else
        {
            printf("\nInvalid character!");
            prefix[0] = '\0';
            return;
        }
    }

    while(top != -1)
    {
        if(stack[top] == ')')
        {
            printf("\nInvalid expression!");
            prefix[0] = '\0';
            return;
        }

        prefix[j++] = stack[top--];
    }

    prefix[j] = '\0';

    /* Reverse the Expression */
    for(i = 0; i < j / 2; i++)
    {
        temp = prefix[i];
        prefix[i] = prefix[j - i - 1];
        prefix[j - i - 1] = temp;
    }

    printf("\nPrefix Expression: %s", prefix);
}

/* Prefix Expression Evaluation */
void evaluate(char prefix[])
{
    int s[MAX];
    int t = -1;
    int i, j, a, b, result;
    char ch;

    for(i = strlen(prefix) - 1; i >= 0; i--)
    {
        ch = prefix[i];

        if(isdigit(ch))
        {
            s[++t] = ch - '0';
        }
        else
        {
            if(precedence(ch) == 0 || t < 1)
            {
                printf("\nInvalid numerical expression!");
                return;
            }

            a = s[t--];
            b = s[t--];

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

                case '^':
                    if(b < 0)
                    {
                        printf("\nNegative exponent not supported!");
                        return;
                    }

                    result = 1;

                    for(j = 0; j < b; j++)
                        result = result * a;

                    break;

                default:
                    printf("\nInvalid operator!");
                    return;
            }

            s[++t] = result;
        }
    }

    if(t == 0)
        printf("\nEvaluation Result: %d", s[t]);
    else
        printf("\nInvalid expression!");
}

/* Main Function */
void main()
{
    char infix[MAX], prefix[MAX];
    int ch;

    clrscr();

    prefix[0] = '\0';

    do
    {
        printf("\n\n----- EXPRESSION MENU -----");
        printf("\n1. Infix to Prefix Conversion");
        printf("\n2. Prefix Evaluation");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                printf("\nEnter Infix Expression: ");
                scanf("%99s", infix);
                convert(infix, prefix);
                break;

            case 2:
                if(prefix[0] == '\0')
                {
                    printf("\nConvert an expression first!");
                }
                else
                {
                    printf("\nPrefix Expression: %s", prefix);
                    evaluate(prefix);
                }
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
