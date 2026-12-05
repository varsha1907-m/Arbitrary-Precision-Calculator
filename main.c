#include "apc.h"

int main(int argc, char *argv[])
{
    BigInt num1 = {NULL, NULL, 1};
    BigInt num2 = {NULL, NULL, 1};
    BigInt result = {NULL, NULL, 1};

    char *operator;

    if (argc != 4)
    {
        printf("\n");
        printf("========================================\n");
        printf("       ARBITRARY PRECISION CALCULATOR\n");
        printf("========================================\n");
        printf("Usage: ./apc number1 operator number2\n");
        printf("Example: ./apc 12345 + 6789\n");
        printf("========================================\n");

        return FAILURE;
    }

    operator = argv[2];

    if (read_number(&num1, argv[1]) == FAILURE)
    {
        printf("Invalid first number!\n");
        return FAILURE;
    }

    if (read_number(&num2, argv[3]) == FAILURE)
    {
        printf("Invalid second number!\n");

        delete_list(&num1.head, &num1.tail);

        return FAILURE;
    }

    if (strcmp(operator, "+") == 0)
    {
        result = addition(&num1, &num2);
    }
    else if (strcmp(operator, "-") == 0)
    {
        result = subtraction(&num1, &num2);
    }
    else if (strcmp(operator, "x") == 0 ||
             strcmp(operator, "X") == 0 ||
             strcmp(operator, "*") == 0)
    {
        result = multiplication(&num1, &num2);
    }
    else if (strcmp(operator, "/") == 0)
    {
        if (num2.head->data == 0 &&
            num2.head == num2.tail)
        {
            printf("Error: Division by zero is not allowed!\n");

            delete_list(&num1.head, &num1.tail);
            delete_list(&num2.head, &num2.tail);

            return FAILURE;
        }

        result = division(&num1, &num2);
    }
    else
    {
        printf("Invalid operator!\n");
        printf("Use +, -, x, *, or /\n");

        delete_list(&num1.head, &num1.tail);
        delete_list(&num2.head, &num2.tail);

        return FAILURE;
    }

    printf("\n");
    printf("========================================\n");
    printf("       ARBITRARY PRECISION CALCULATOR\n");
    printf("========================================\n");

    printf("\nINPUT DETAILS\n");
    printf("----------------------------------------\n");

    printf("First Number  : ");
    print_number(&num1);

    printf("\nOperator      : %s", operator);

    printf("\nSecond Number : ");
    print_number(&num2);

    printf("\n\nRESULT\n");
    printf("----------------------------------------\n");

    printf("Answer        : ");
    print_number(&result);

    printf("\n\nCalculation completed successfully!\n");

    printf("========================================\n");

    delete_list(&num1.head, &num1.tail);
    delete_list(&num2.head, &num2.tail);
    delete_list(&result.head, &result.tail);

    return SUCCESS;
}