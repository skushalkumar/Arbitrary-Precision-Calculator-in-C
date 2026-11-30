
#include "main.h"

int division(Dlist *head1, Dlist *head2,
             Dlist **headr, Dlist **tailr)
{
    Dlist *head3 = NULL;
    Dlist *tail3 = NULL;
    Dlist *headm = NULL;
    Dlist *tailm = NULL;
    Dlist *temp = head2;

    // Check whether either operand list is empty.
    if (head1 == NULL || head2 == NULL)
        return FAILURE;

    // Initialize the result list pointers.
    *headr = NULL;
    *tailr = NULL;

    // Find the tail node of the divisor list.
    while (head2->next != NULL)
    {
        head2 = head2->next;
    }

    Dlist *tail2 = head2;
    head2 = temp;

    // Check whether the divisor contains only zeros.
    Dlist *check = head2;

    while (check != NULL && check->data == 0)
    {
        check = check->next;
    }

    if (check == NULL)
        return FAILURE;

    // Process each digit of the dividend from left to right.
    while (head1 != NULL)
    {
        int count = 0;
        int data = head1->data;

        Dlist *newnode = malloc(sizeof(Dlist));       // Allocate memory for the new remainder digit.

        if (newnode == NULL)                          // Check whether memory allocation failed.
            return FAILURE;

        newnode->data = data;                         // Store the current dividend digit.
        newnode->next = NULL;                         // Initialize the next pointer.
        newnode->prev = NULL;                         // Initialize the previous pointer.

        // Insert the digit at the end of the remainder list.
        if (head3 == NULL)
        {
            head3 = newnode;
            tail3 = newnode;
        }
        else
        {
            tail3->next = newnode;
            newnode->prev = tail3;
            tail3 = newnode;
        }

        // Remove unnecessary leading zeros from the remainder.
        remove_leading_zeros(&head3, &tail3);

        // Continue subtraction while the remainder is greater than or equal to the divisor.
        while (compare_list(head3, head2) >= 0)
        {
            headm = NULL;
            tailm = NULL;

            // Subtract the divisor from the current remainder.
            if (subtraction(tail3, tail2, &headm, &tailm) == FAILURE)
            {
                delete_list(&head3, &tail3);
                return FAILURE;
            }

            count++;                                  // Increment the quotient digit.

            // Delete the previous remainder list.
            delete_list(&head3, &tail3);

            // Update the remainder with the subtraction result.
            head3 = headm;
            tail3 = tailm;

            // Reset the temporary result pointers.
            headm = NULL;
            tailm = NULL;

            // Remove unnecessary leading zeros from the new remainder.
            remove_leading_zeros(&head3, &tail3);
        }

        // Insert the calculated quotient digit into the result list.
        if (insert_last(headr, tailr, count) == FAILURE)
        {
            delete_list(&head3, &tail3);
            return FAILURE;
        }

        // Move to the next digit of the dividend.
        head1 = head1->next;
    }

    // Return the successfully calculated quotient.
    delete_list(&head3, &tail3);

    return SUCCESS;
}
