
#include "main.h"

int delete_list(Dlist **head, Dlist **tail)
{
    if (*head == NULL)                             // Check whether the linked list is empty.
        return FAILURE;

    while ((*head)->next != NULL)                  // Traverse until the last node.
    {
        *head = (*head)->next;                     // Move the head pointer to the next node.
        free((*head)->prev);                       // Free the previous node.
    }

    free(*head);                                   // Free the last remaining node.

    *head = *tail = NULL;                          // Reset both head and tail pointers.

    return SUCCESS;                                // Return success after deleting the list.
}
