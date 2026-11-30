
#include "main.h"

int subtraction(Dlist *tail1, Dlist *tail2,
                Dlist **headr, Dlist **tailr)
{
    int borrow = 0;
    int result = 0;
    int temp = 0;

    // Initialize the result list pointers.
    *headr = NULL;
    *tailr = NULL;

    // Continue subtraction until both operand lists are exhausted.
    while (tail1 != NULL || tail2 != NULL)
    {
        // Get the current digit from the first operand.
        if (tail1 != NULL)
            temp = tail1->data;
        else
            temp = 0;

        // Apply the borrow from the previous digit.
        if (borrow == 1)
            temp = temp - 1;

        // Subtract digits when both operands have remaining nodes.
        if (tail1 != NULL && tail2 != NULL)
        {
            // Check whether the current digit is sufficient for subtraction.
            if (temp >= tail2->data)
            {
                result = temp - tail2->data;
                borrow = 0;
            }
            else
            {
                // Borrow one from the next higher digit.
                result = (temp + 10) - tail2->data;
                borrow = 1;
            }

            // Move both operand pointers to the previous digits.
            tail1 = tail1->prev;
            tail2 = tail2->prev;
        }
        // Process remaining digits when the second operand is exhausted.
        else if (tail1 != NULL && tail2 == NULL)
        {
            // Check whether the current digit still needs a borrow.
            if (temp < 0)
            {
                result = temp + 10;
                borrow = 1;
            }
            else
            {
                result = temp;
                borrow = 0;
            }

            // Move to the previous digit of the first operand.
            tail1 = tail1->prev;
        }
        // Handle remaining digits of the second operand.
        else if (tail1 == NULL && tail2 != NULL)
        {
            result = (temp + 10) - tail2->data;
            borrow = 1;

            // Move to the previous digit of the second operand.
            tail2 = tail2->prev;
        }

        // Allocate memory for the result digit.
        Dlist *newnode = malloc(sizeof(Dlist));

        // Check whether memory allocation failed.
        if (newnode == NULL)
        {
            return FAILURE;
        }

        newnode->data = result;
        newnode->prev = NULL;
        newnode->next = NULL;

        // Insert the first result node into the list.
        if (*headr == NULL)
        {
            *headr = newnode;
            *tailr = newnode;
        }
        else
        {
            // Insert the new result digit at the beginning.
            newnode->next = *headr;
            (*headr)->prev = newnode;
            *headr = newnode;
        }
    }

    // Remove unnecessary leading zeros while preserving one zero.
    while (*headr != NULL &&
           (*headr)->data == 0 &&
           (*headr)->next != NULL)
    {
        Dlist *tempnode = *headr;

        // Move the head pointer to the next node.
        *headr = (*headr)->next;

        // Update the previous pointer of the new head.
        (*headr)->prev = NULL;

        // Free the removed leading-zero node.
        free(tempnode);
    }

    return SUCCESS;
}
