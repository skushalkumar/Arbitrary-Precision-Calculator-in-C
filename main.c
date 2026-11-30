
/*
Name        : S. Kushal Kumar (26012B_094)
Date        : 03/11/2026
Description : Arbitrary Precision Calculator

This project performs arithmetic operations such as addition,subtraction, multiplication, and division on very large numbers
that cannot be handled using normal data types.

The numbers are stored digit by digit in doubly linked liststo efficiently perform large integer calculations.

compare_list : Compares two doubly linked lists and determines whether the first number is greater, smaller, or equal.

isvalidate_operand : Validates whether the given input string contains valid numeric characters.

isvalidate_operator : Checks whether the entered operator is a supported arithmetic operator.

createlist : Creates a doubly linked list by storing each digit of the given operand in a separate node.

print_result : Displays the digits stored in the result linked list in the correct numerical order.

remove_leading_zeros : Removes unnecessary leading zeros from the beginning of the linked list.

delete_list : Deletes all nodes in the doubly linked list and resets the head and tail pointers to NULL.

insert_first : Inserts a new node at the beginning of the doubly linked list.

insert_last : Inserts a new node at the end of the doubly linked list.

addition : Performs addition of two large numbers using doubly linked lists and stores the result in a separate list.

subtraction : Performs subtraction of two large numbers using doubly linked lists and stores the result separately.

Multiplication : Performs multiplication of two large numbers using doubly linked list representation.

division : Performs division of two large numbers and stores the quotient in a separate linked list.
*/

#include "main.h"

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;
    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;
    Dlist *headr = NULL;
    Dlist *tailr = NULL;

    char sign1 = '+', sign2 = '+';

    // Check whether exactly three command-line arguments are passed.
    if (argc != 4)
    {
        printf("Usage: ./a.out <operand1> <operator> <operand2>\n");  // Display the correct command-line argument format.
        return 0;
    }

    // Check whether both operands are invalid.
    if (isvalidate_operand(argv[1]) == 0 &&
        isvalidate_operand(argv[3]) == 0)
    {
        printf("ERROR: Both operands are invalid.\n");     // Display an error message when both operands are invalid.
        return 0;
    }

    // Validate the first operand.
    if (isvalidate_operand(argv[1]) == 0)
    {
        printf("ERROR: Operand 1 is invalid.\n");     // Display an error message when the first operand is invalid.
        return 0;
    }

    // Validate the second operand.
    if (isvalidate_operand(argv[3]) == 0)
    {
        printf("ERROR: Operand 2 is invalid.\n");     // Display an error message when the second operand is invalid.
        return 0;
    }

    // Validate the arithmetic operator.
    if (isvalidate_operator(argv[2]) == 0)
    {
        printf("ERROR: Invalid operator.\n");     // Display an error message when the entered operator is invalid.
        return 0;
    }

    printf("INFO: Both operands are valid.\n");               // Display operand validation status.
    printf("INFO: Operator is valid.\n\n");                   // Display operator validation status.

    // Create a doubly linked list for the first operand.
    if (createlist(argv[1], &head1, &tail1))
    {
        printf("Operand1 -> ");

        // Display the negative sign if the first operand is negative.
        if (argv[1][0] == '-')
            printf("-");

        print_result(head1);
    }

    char operator = argv[2][0];

    printf("Operator -> %c\n", operator);

    // Create a doubly linked list for the second operand.
    if (createlist(argv[3], &head2, &tail2))
    {
        printf("Operand2 -> ");

        // Display the negative sign if the second operand is negative.
        if (argv[3][0] == '-')
            printf("-");

        print_result(head2);
    }

    // Identify the sign of the first operand.
    if (argv[1][0] == '+' || argv[1][0] == '-')
        sign1 = argv[1][0];

    // Identify the sign of the second operand.
    if (argv[3][0] == '+' || argv[3][0] == '-')
        sign2 = argv[3][0];

    // Compare the absolute values of both operands.
    int cmp = compare_list(head1, head2);

    char result_sign = '+';

    printf("Result   -> ");

    // Select the arithmetic operation based on the entered operator.
    switch (operator)
    {
        case '+':
        {
            // Add both positive operands.
            if (sign1 == '+' && sign2 == '+')
            {
                addition(tail1, tail2, &headr, &tailr);
                result_sign = '+';
            }
            // Handle addition of a positive and a negative operand.
            else if (sign1 == '+' && sign2 == '-')
            {
                // Check whether the first operand is greater or equal.
                if (cmp >= 0)
                {
                    subtraction(tail1, tail2, &headr, &tailr);
                    result_sign = '+';
                }
                else
                {
                    subtraction(tail2, tail1, &headr, &tailr);
                    result_sign = '-';
                }
            }
            // Handle addition of a negative and a positive operand.
            else if (sign1 == '-' && sign2 == '+')
            {
                // Check whether the first operand is greater or equal.
                if (cmp >= 0)
                {
                    subtraction(tail1, tail2, &headr, &tailr);
                    result_sign = '-';
                }
                else
                {
                    subtraction(tail2, tail1, &headr, &tailr);
                    result_sign = '+';
                }
            }
            // Add both negative operands.
            else if (sign1 == '-' && sign2 == '-')
            {
                addition(tail1, tail2, &headr, &tailr);
                result_sign = '-';
            }

            // Display the negative sign if the result is negative and non-zero.
            if (result_sign == '-' &&
                !(headr->data == 0 && headr == tailr))
                printf("-");

            print_result(headr);
            printf("\n");
            break;
        }

        case '-':
        {
            // Check whether the first operand has a greater absolute value.
            if (cmp > 0)
            {
                // Subtract two positive operands.
                if (sign1 == '+' && sign2 == '+')
                {
                    subtraction(tail1, tail2, &headr, &tailr);
                    result_sign = '+';
                }
                // Subtracting a negative operand is equivalent to addition.
                else if (sign1 == '+' && sign2 == '-')
                {
                    addition(tail1, tail2, &headr, &tailr);
                    result_sign = '+';
                }
                // Subtract a positive operand from a negative operand.
                else if (sign1 == '-' && sign2 == '+')
                {
                    addition(tail1, tail2, &headr, &tailr);
                    result_sign = '-';
                }
                // Subtract two negative operands.
                else if (sign1 == '-' && sign2 == '-')
                {
                    subtraction(tail1, tail2, &headr, &tailr);
                    result_sign = '-';
                }
            }
            // Check whether the second operand has a greater absolute value.
            else if (cmp < 0)
            {
                // Reverse subtraction to avoid a negative intermediate value.
                if (sign1 == '+' && sign2 == '+')
                {
                    subtraction(tail2, tail1, &headr, &tailr);
                    result_sign = '-';
                }
                else if (sign1 == '+' && sign2 == '-')
                {
                    addition(tail1, tail2, &headr, &tailr);
                    result_sign = '+';
                }
                else if (sign1 == '-' && sign2 == '+')
                {
                    addition(tail1, tail2, &headr, &tailr);
                    result_sign = '-';
                }
                else if (sign1 == '-' && sign2 == '-')
                {
                    subtraction(tail2, tail1, &headr, &tailr);
                    result_sign = '+';
                }
            }
            // both operands are having same absolute values but signs are different

            else if (sign1 == '-' && sign2 == '+')          // Check whether the first operand is negative and the second is positive.
            {
                addition(tail1, tail2, &headr, &tailr);     // Add the absolute values of both operands.
                result_sign = '-';                          // Assign a negative sign to the result.
            }
            else if (sign1 == '+' && sign2 == '-')          // Check whether the first operand is positive and the second is negative.
            {
                addition(tail1, tail2, &headr, &tailr);     // Add the absolute values of both operands.
                result_sign = '+';                          // Assign a positive sign to the result.
            }
            // Handle subtraction when both absolute values are equal.
            else
            {
                Dlist *new = malloc(sizeof(Dlist));

                // Check whether memory allocation failed.
                if (new == NULL)
                {
                    printf("Memory allocation failed\n");
                    return FAILURE;
                }

                new->prev = NULL;
                new->data = 0;
                new->next = NULL;

                headr = tailr = new;
                result_sign = '+';
            }

            // Display the negative sign if the result is negative.
            if (result_sign == '-' &&
                !(headr->data == 0 && headr == tailr))
                printf("-");

            print_result(headr);
            break;
        }

        case 'x':
        case 'X':
        {
            // Check whether either operand is zero.
            if (head1->data == 0 || head2->data == 0)
            {
                Dlist *new = malloc(sizeof(Dlist));

                // Check whether memory allocation failed.
                if (new == NULL)
                {
                    printf("Memory allocation failed\n");
                    return FAILURE;
                }

                new->prev = NULL;
                new->data = 0;
                new->next = NULL;

                headr = tailr = new;
                sign1 = sign2 = '+';
            }
            else
            {
                // Perform multiplication when both operands are non-zero.
                Multiplication(tail1, tail2, &headr, &tailr);
            }

            // Assign a negative sign when operand signs are different.
            if (sign1 != sign2 &&
                !(headr->data == 0 && headr == tailr))
                printf("-");

            print_result(headr);
            break;
        }

        case '/':
        {
            // Check whether the divisor is zero.
            if (head2->data == 0 && head2 == tail2)
            {
                printf("Division by zero is undefined\n");
                break;
            }

            // Compare the absolute values of both operands.
            cmp = compare_list(head1, head2);

            // Check whether the first operand is smaller.
            if (cmp < 0)
            {
                // Store zero as the quotient.
                Dlist *new = malloc(sizeof(Dlist));

                // Check whether memory allocation failed.
                if (new == NULL)
                {
                    printf("Memory allocation failed\n");
                    return FAILURE;
                }

                new->prev = NULL;
                new->data = 0;
                new->next = NULL;

                headr = tailr = new;
            }
            // Check whether both operands are equal.
            else if (cmp == 0)
            {
                // Store one as the quotient.
                Dlist *new = malloc(sizeof(Dlist));

                // Check whether memory allocation failed.
                if (new == NULL)
                {
                    printf("Memory allocation failed\n");
                    return FAILURE;
                }

                new->prev = NULL;
                new->data = 1;
                new->next = NULL;

                headr = tailr = new;
            }
            else
            {
                // Perform division when the first operand is greater.
                division(head1, head2, &headr, &tailr);
            }

            // Remove unnecessary leading zeros from the quotient.
            remove_leading_zeros(&headr, &tailr);

            // Display a negative sign when operand signs are different.
            if (sign1 != sign2 &&
                !(headr->data == 0 && headr == tailr))
                printf("-");

            print_result(headr);
            break;
        }
    }

    return 0;
}
