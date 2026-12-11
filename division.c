#include "apc.h"

void divide(dlist **head1, dlist **tail1, dlist **head2, dlist **tail2, dlist **headR, dlist **tailR)
{
    // Start traversing the dividend from the most significant digit
    dlist *temp = *head1;

    // Create a temporary list to store the remainder
    dlist *rem_head = NULL;
    dlist *rem_tail = NULL;

    // Create a temporary list to store the subtraction result
    dlist *sub_head = NULL;
    dlist *sub_tail = NULL;

    // Store the current quotient digit
    int qdigit;

    // Check whether the divisor is empty or zero
    if (*head2 == NULL)
    {
        printf("INFO : Division by zero!\n");
        return;
    }

    // Process each digit of the dividend
    while (temp)
    {
        // Append the current dividend digit to the remainder
        insert_last(&rem_head, &rem_tail, temp->data);
        // Removing Leading zeroes in reminder
        while (rem_head != NULL &&rem_head != rem_tail &&rem_head->data == 0)
        {
            delete_first(&rem_head, &rem_tail);
        }
        // Initialize the quotient digit
        qdigit = 0;
        // Subtract the divisor until the remainder becomes smaller
        while (list_compare(&rem_head, head2) >= 0)
        {
            // Subtract the divisor from the current remainder
            sub(&rem_head, &rem_tail,
                head2, tail2,
                &sub_head, &sub_tail);
            // Delete the old remainder list
            delete_list(&rem_head, &rem_tail);
            // Make the subtraction result the new remainder
            rem_head = sub_head;
            rem_tail = sub_tail;
            // Reset the temporary subtraction list
            sub_head = NULL;
            sub_tail = NULL;
            // Increment the quotient digit
            qdigit++;
        }

        // Store the quotient digit after processing the current dividend digit
        if (*headR != NULL || qdigit != 0)
        {
            insert_last(headR, tailR, qdigit);
        }
        // Move to the next digit of the dividend
        temp = temp->next;
    }

    // Store zero when the quotient is zero
    if (*headR == NULL)
    {
        insert_last(headR, tailR, 0);
    }
    // Free the temporary remainder list
    delete_list(&rem_head, &rem_tail);
}
