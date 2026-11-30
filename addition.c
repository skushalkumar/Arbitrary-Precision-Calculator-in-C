#include <stdlib.h>
#include "main.h"

int addition(Dlist *tail1, Dlist *tail2, Dlist **headr, Dlist **tailr)
{
    int carry = 0;                                      // Initialize carry to zero.
    int result = 0;                                     // Store the sum of digits.

    while (tail1 != NULL || tail2 != NULL || carry != 0) // Continue until both lists and carry are exhausted.
    {
        if (tail1 != NULL && tail2 != NULL)             // Check whether both lists have digits.
        {
            result = tail1->data + tail2->data + carry; // Add both digits and carry.
            tail1 = tail1->prev;                        // Move to the previous digit of the first number.
            tail2 = tail2->prev;                        // Move to the previous digit of the second number.
        }
        else if (tail1 != NULL)                         // Check whether the first list has remaining digits.
        {
            result = tail1->data + carry;               // Add the remaining digit and carry.
            tail1 = tail1->prev;                        // Move to the previous digit.
        }
        else if (tail2 != NULL)                         // Check whether the second list has remaining digits.
        {
            result = tail2->data + carry;               // Add the remaining digit and carry.
            tail2 = tail2->prev;                        // Move to the previous digit.
        }
        else
        {
            result = carry;                             // Process the remaining carry.
        }

        carry = result / 10;                             // Calculate the next carry.
        result = result % 10;                            // Extract the result digit.

        Dlist *newnode = malloc(sizeof(Dlist));          // Allocate memory for a result node.
        if (newnode == NULL)                             // Check memory allocation.
        {
            delete_list(headr, tailr);                   // Free the partially created result list.
            return FAILURE;                              // Return failure.
        }

        newnode->data = result;                          // Store the result digit.
        newnode->prev = NULL;                            // Initialize the previous pointer.
        newnode->next = NULL;                            // Initialize the next pointer.

        if (*headr == NULL)                              // Check whether the result list is empty.
        {
            *headr = newnode;                            // Update the head pointer.
            *tailr = newnode;                            // Update the tail pointer.
        }
        else
        {
            newnode->next = *headr;                      // Link the new node to the current head.
            (*headr)->prev = newnode;                    // Update the previous pointer of the old head.
            *headr = newnode;                            // Update the head pointer.
        }
    }

    return SUCCESS;                                      // Return success.
}