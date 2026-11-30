
#include "main.h"

int Multiplication(Dlist *tail1, Dlist *tail2,
                   Dlist **headr, Dlist **tailr)
{
    Dlist *headm1 = NULL;
    Dlist *tailm1 = NULL;
    Dlist *headm2 = NULL;
    Dlist *tailm2 = NULL;

    Dlist *temp1 = tail1;
    Dlist *temp2 = tail2;

    int count = 0;

    // Initialize the result list pointers.
    *headr = NULL;
    *tailr = NULL;

    // Traverse the second operand from the least significant digit.
    while (temp2 != NULL)
    {
        // Append zeros according to the current multiplication position.
        for (int j = count; j > 0; j--)
        {
            insert_first(&headm2, &tailm2, 0);
        }

        int carry = 0;
        int result = 0;

        // Multiply the current digit with every digit of the first operand.
        while (temp1 != NULL)
        {
            result = (temp1->data * temp2->data) + carry;

            // Move to the previous digit of the first operand.
            temp1 = temp1->prev;

            // Calculate carry and the current result digit.
            carry = result / 10;
            result = result % 10;

            // Store the first partial product in the first temporary list.
            if (count == 0)
            {
                insert_first(&headm1, &tailm1, result);
            }
            else
            {
                // Store subsequent partial products in the second temporary list.
                insert_first(&headm2, &tailm2, result);
            }
        }

        // Store the remaining carry in the appropriate temporary list.
        while (carry != 0)
        {
            if (count == 0)
            {
                insert_first(&headm1, &tailm1, carry % 10);
            }
            else
            {
                insert_first(&headm2, &tailm2, carry % 10);
            }

            carry = carry / 10;
        }

        // Add the current partial product to the previous result.
        if (count != 0)
        {
            addition(tailm1, tailm2, headr, tailr);

            // Delete temporary lists after adding the partial products.
            delete_list(&headm1, &tailm1);
            delete_list(&headm2, &tailm2);

            // Store the addition result as the new intermediate result.
            headm1 = *headr;
            tailm1 = *tailr;

            // Reset the result pointers for the next addition.
            *headr = NULL;
            *tailr = NULL;
        }

        // Move to the next digit of the second operand.
        count++;

        // Reset the first operand pointer for the next multiplication.
        temp1 = tail1;
        temp2 = temp2->prev;
    }

    // Assign the final multiplication result to the output list.
    *headr = headm1;
    *tailr = tailm1;

    return SUCCESS;
}
