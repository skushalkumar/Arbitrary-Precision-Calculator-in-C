
#include "main.h"

int isvalidate_operand(char *ch)
{
    int i = 0;

    // Skip the optional positive or negative sign.
    if (ch[i] == '+' || ch[i] == '-')
        i++;

    // Reject the operand if it contains only a sign.
    if (ch[i] == '\0')
        return 0;

    // Validate whether all remaining characters are digits.
    while (ch[i] != '\0')
    {
        // Check whether the current character is between 0 and 9.
        if (ch[i] >= '0' && ch[i] <= '9')
            i++;
        else
            return 0;
    }

    return 1;
}

int isvalidate_operator(char *ch)
{
    // Check whether the operator string is NULL.
    if (ch == NULL)
        return 0;

    // Check whether the operator contains exactly one valid character.
    if (ch[1] != '\0')
        return 0;

    // Validate the supported arithmetic operators.
    if (ch[0] == '+' || ch[0] == '-' ||
        ch[0] == 'x' || ch[0] == 'X' ||
        ch[0] == '/')
        return 1;

    return 0;
}
