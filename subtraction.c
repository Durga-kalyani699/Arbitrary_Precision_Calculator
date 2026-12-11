#include "apc.h"

// Compare the two numbers and determine the order of subtraction
int subtract(dlist **head1,dlist **tail1,dlist **head2,dlist **tail2,dlist **headR,dlist **tailR)
{
    // Initialize the sign flag of the result
    int flag=0;
    // Compare the two input numbers
    int ret=list_compare(head1,head2);
    // Perform subtraction in the correct order based on comparison
    if(ret!=1)
    {
        sub(head2,tail2,head1,tail1,headR,tailR);
        // Set flag when the second number is larger
        flag=1;
    }
    else
    sub(head1,tail1,head2,tail2,headR,tailR);

    // Return the sign flag of the result
    return flag;
}

// Perform digit-by-digit subtraction using borrow
void sub(dlist **head1,dlist **tail1,dlist **head2,dlist **tail2,dlist **headR,dlist **tailR)
{
    // Start traversal from the least significant digits
    dlist *temp1=*tail1;
    dlist *temp2=*tail2;
    // Initialize result and borrow variables
    int data,b=0;
    // Continue until all digits are processed
    while(temp1 || temp2)
    {
        // Subtract corresponding digits from both numbers
        if(temp1&&temp2)
        {
            // Subtract digits along with the borrow
            data=temp1->data-b-temp2->data; 
            // Handle borrow when the result digit is negative
            if(data<0)
            {
                data=data+10; 
                b=1;
            }
            else
            {
                // Clear borrow when it is not required
                b=0;
            }
            // Store the result digit at the beginning of the result list
            insert_first(headR,tailR,data);
            // Move to the previous digits
            temp1=temp1->prev;
            temp2=temp2->prev;
        }
        // Process remaining digits of the first number
        else if(temp1 != NULL && temp2 == NULL)
        {
            // Subtract the borrow from the remaining digit
            data=temp1->data-b;
            // Handle borrow when the result digit is negative
            if(data<0)
            {
                data=data+10;
                b=1;
            }
            else
            {
                // Clear borrow when it is not required
                b=0;
            }
            // Store the result digit in the result list
            insert_first(headR,tailR,data);
            // Move to the previous digit

            temp1=temp1->prev;
        }
    }

    // Remove leading zeroes from the result
    while(*headR != NULL && *headR != *tailR && (*headR)->data == 0)
    {
        dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }
}