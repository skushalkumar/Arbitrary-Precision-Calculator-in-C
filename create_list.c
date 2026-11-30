
#include "main.h"

int createlist(char arr[], Dlist **head, Dlist **tail)
{
    int i = 0;

    // Skip the optional positive or negative sign.
    if (arr[i] == '+' || arr[i] == '-')
        i++;

    // Skip unnecessary leading zeros.
    while (arr[i] == '0')
        i++;

    // Check whether the operand contains only zeros.
    if (arr[i] == '\0')
    {
        Dlist *newnode = malloc(sizeof(Dlist));       // Allocate memory for the zero node.

        if (newnode == NULL)                          // Check whether memory allocation failed.
            return FAILURE;

        newnode->data = 0;                            // Store zero in the node.
        newnode->prev = NULL;                         // Initialize the previous pointer.
        newnode->next = NULL;                         // Initialize the next pointer.

        *head = *tail = newnode;                      // Update both head and tail pointers.

        return SUCCESS;
    }

    // Traverse the operand string until the null character.
    while (arr[i] != '\0')
    {
        Dlist *newnode = malloc(sizeof(Dlist));       // Allocate memory for a new node.

        if (newnode == NULL)                          // Check whether memory allocation failed.
            return FAILURE;

        newnode->data = arr[i] - '0';                 // Convert the character into an integer digit.
        newnode->next = NULL;                         // Initialize the next pointer.
        newnode->prev = NULL;                         // Initialize the previous pointer.

        // Check whether the linked list is empty.
        if (*head == NULL)
        {
            *head = newnode;                          // Set the new node as the head.
            *tail = newnode;                          // Set the new node as the tail.
        }
        else
        {
            newnode->prev = *tail;                    // Link the new node to the previous tail.
            (*tail)->next = newnode;                  // Connect the previous tail to the new node.
            *tail = newnode;                          // Update the tail pointer.
        }

        i++;                                          // Move to the next character.
    }

    return SUCCESS;                                   // Return success after creating the list.
}
