
#include "main.h"

int insert_first(Dlist **headm2, Dlist **tailm2, int value)
{
    Dlist *newnode = malloc(sizeof(Dlist));       // Allocate memory for the new node.

    if (newnode == NULL)                           // Check whether memory allocation failed.
    {
        return FAILURE;
    }

    newnode->data = value;                         // Store the given value in the new node.
    newnode->prev = NULL;                          // Initialize the previous pointer to NULL.
    newnode->next = NULL;                          // Initialize the next pointer to NULL.

    if (*headm2 == NULL)                           // Check whether the linked list is empty.
    {
        *headm2 = newnode;                         // Update the head pointer.
        *tailm2 = newnode;                         // Update the tail pointer.
    }
    else
    {
        newnode->next = *headm2;                   // Link the new node to the current head.
        (*headm2)->prev = newnode;                 // Update the previous pointer of the old head.
        *headm2 = newnode;                         // Update the head pointer to the new node.
    }

    return SUCCESS;                                // Return success after insertion.
}
