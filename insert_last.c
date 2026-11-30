
#include "main.h"

int insert_last(Dlist **headm2, Dlist **tailm2, int value)
{
    Dlist *newnode = malloc(sizeof(Dlist));     // Allocate memory for the new node.

    if (newnode == NULL)                         // Check whether memory allocation failed.
    {
        return FAILURE;
    }

    newnode->data = value;                       // Store the given value in the new node.
    newnode->next = NULL;                        // Initialize the next pointer to NULL.
    newnode->prev = NULL;                        // Initialize the previous pointer to NULL.

    if (*headm2 == NULL)                         // Check whether the linked list is empty.
    {
        *headm2 = newnode;                       // Update the head pointer.
        *tailm2 = newnode;                       // Update the tail pointer.
    }
    else
    {
        (*tailm2)->next = newnode;               // Link the current tail to the new node.
        newnode->prev = *tailm2;                 // Establish the backward link.
        *tailm2 = newnode;                       // Update the tail pointer to the new node.
    }

    return SUCCESS;                              // Return success after insertion.
}
