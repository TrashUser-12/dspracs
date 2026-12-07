#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

/* Operator Precedence */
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

/* Infix to Postfix Conversion */
void convert(char infix[], char postfix[])
{
    int i, j = 0, expect = 1;
    char ch;

    top = -1;
    postfix[0] = '\0';

    for(i = 0; infix[i] != '\0'; i++)
    {
        ch = infix[i];

        if(isalnum(ch))
        {
            if(expect == 0)
                goto invalid;

            postfix[j++] = ch;
            expect = 0;
        }
        else if(ch == '(')
        {
            if(expect == 0)
                goto invalid;

            stack[++top] = ch;
        }
        else if(ch == ')')
        {
            if(expect == 1)
                goto invalid;

            while(top != -1 && stack[top] != '(')
            {
                postfix[j++] = stack[top--];
            }

            if(top == -1)
                goto invalid;

            top--;
        }
        else if(precedence(ch) != 0)
        {
            if(expect == 1)
                goto invalid;

            while(top != -1 && stack[top] != '(' &&
                 (precedence(stack[top]) > precedence(ch) ||
                 (precedence(stack[top]) == precedence(ch)
                  && ch != '^')))
            {
                postfix[j++] = stack[top--];
            }

            stack[++top] = ch;
            expect = 1;
        }
        else
        {
            goto invalid;
        }
    }

    if(expect == 1)
        goto invalid;

    while(top != -1)
    {
        if(stack[top] == '(')
            goto invalid;

        postfix[j++] = stack[top--];
    }

    postfix[j] = '\0';

    printf("\nPostfix Expression: %s", postfix);
    return;

    invalid:
        postfix[0] = '\0';
        printf("\nInvalid infix expression!");
}

/* Postfix Evaluation */
void evaluate(char postfix[])
{
    int s[MAX];
    int t = -1;
    int i, j, a, b, result;
    char ch;

    for(i = 0; postfix[i] != '\0'; i++)
    {
        ch = postfix[i];

        if(isdigit(ch))
        {
            s[++t] = ch - '0';
        }
        else
        {
            if(t < 1 || precedence(ch) == 0)
            {
                printf("\nInvalid numerical expression!");
                return;
            }

            b = s[t--];
            a = s[t--];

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
    char infix[MAX], postfix[MAX];
    int ch;

    clrscr();

    postfix[0] = '\0';

    do
    {
        printf("\n\n----- EXPRESSION MENU -----");
        printf("\n1. Infix to Postfix Conversion");
        printf("\n2. Postfix Evaluation");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                printf("\nEnter Infix Expression: ");
                scanf("%99s", infix);

                convert(infix, postfix);
                break;

            case 2:
                if(postfix[0] == '\0')
                {
                    printf("\nConvert an expression first!");
                }
                else
                {
                    printf("\nPostfix Expression: %s",
                           postfix);

                    evaluate(postfix);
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
