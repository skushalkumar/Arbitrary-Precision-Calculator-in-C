
#include "main.h"

void print_result(Dlist *head)
{
    // Check whether the linked list is empty.
    if (head == NULL)
    {
        printf("INFO : LIST IS EMPTY");
    }
    else
    {
        // Traverse the linked list and print each digit.
        while (head != NULL)
        {
            printf("%d", head->data);

            // Move to the next node.
            head = head->next;
        }
    }

    // Move the cursor to the next line after printing the result.
    printf("\n");
}
