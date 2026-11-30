
#include "main.h"

void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    while (*head != NULL &&                     // Check whether the list is not empty.
           (*head)->data == 0 &&                // Check whether the first node contains zero.
           *head != *tail)                      // Ensure at least one node remains in the list.
    {
        Dlist *temp = *head;                    // Store the current head node temporarily.

        *head = (*head)->next;                  // Move the head pointer to the next node.

        (*head)->prev = NULL;                   // Update the previous pointer of the new head.

        free(temp);                             // Free the removed leading-zero node.
    }
}
