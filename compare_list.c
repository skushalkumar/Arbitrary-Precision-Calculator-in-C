
#include "main.h"

int compare_list(Dlist *head1, Dlist *head2)
{
    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    int len1 = 0;
    int len2 = 0;

    // Count the number of nodes in the first linked list.
    while (temp1 != NULL)
    {
        len1++;
        temp1 = temp1->next;
    }

    // Count the number of nodes in the second linked list.
    while (temp2 != NULL)
    {
        len2++;
        temp2 = temp2->next;
    }

    // Return 1 if the first number has more digits.
    if (len1 > len2)
        return 1;

    // Return -1 if the second number has more digits.
    else if (len1 < len2)
        return -1;

    // Compare digits when both numbers have equal lengths.
    else
    {
        while (head1 != NULL && head2 != NULL)
        {
            // Move to the next digits when current digits are equal.
            if (head1->data == head2->data)
            {
                head1 = head1->next;
                head2 = head2->next;
            }
            // Return 1 if the first digit is greater.
            else if (head1->data > head2->data)
            {
                return 1;
            }
            // Return -1 if the second digit is greater.
            else if (head1->data < head2->data)
            {
                return -1;
            }
        }
    }

    return 0;                                      // Return 0 when both numbers are equal.
}
