#include "apc.h"

void add(dlist **head1,dlist **tail1,dlist **head2,dlist **tail2,dlist **headR,dlist **tailR)
{
    // Start traversal from the least significant digit of both numbers
    dlist *temp1=*tail1;
    dlist *temp2=*tail2;

    // Initialize data and carry variables
    int data,c=0;

    // Continue until all digits of both numbers are processed
    while(temp1 || temp2)
    {
        // Add corresponding digits along with the carry
        if(temp1&&temp2)
        {
            data=temp1->data+temp2->data+c;
            // Store the result digit at the beginning of the result list
            insert_first(headR,tailR,data % 10);
            // Calculate carry for the next digit
            c=data/10;
            // Move to the previous digits
            temp1=temp1->prev;
            temp2=temp2->prev;
        }
        // Process remaining digits of the first number
        else if(temp1)
        {
            data=temp1->data + c;
            // Store the result digit at the beginning of the result list
            insert_first(headR,tailR,data%10);
            // Calculate carry for the next digit
            c=data/10;
            // Move to the previous digits
            temp1=temp1->prev;
        }
        // Process remaining digits of the second number
        else
        {
            data=temp2->data + c;
            // Store the result digit at the beginning of the result list
            insert_first(headR,tailR,data%10);
            // Calculate carry for the next digit
            c=data/10;
            // Move to the previous digits
            temp2=temp2->prev;
        }
    }
    // Insert the final carry if it exists
    if(c)
    {
        insert_first(headR,tailR,c);
    }

    // Removing Leading zeroes in result
    while (*headR != NULL && *headR != *tailR && (*headR)->data == 0)
    {
        dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }
}

