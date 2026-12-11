#include "apc.h"

void multiply(dlist **head1,dlist **tail1,dlist **head2,dlist **tail2,dlist **headR,dlist **tailR)
{
    // Start from the least significant digit of both numbers
    dlist *temp1=*tail1;
    dlist *temp2=*tail2;
    // Create temporary lists for partial products and final addition
    dlist *headR1=NULL;
    dlist *tailR1=NULL;
    dlist *headR2=NULL;
    dlist *tailR2=NULL;
    // Initialize product, carry and position variables
    int data,c,n=0;
    // Process each digit of the second number
    while(temp2)
    {
        // Reset the first number pointer for each partial product
        temp1=*tail1;
        c=0;
        // Add zeroes according to the position of the current digit
        int k=n;
        // Multiply the current digit with every digit of the first number
        while(k!=0)
        {
            insert_first(&headR2,&tailR2,0);
            k--;
        }
        while(temp1)
        {
            // Calculate the product along with the carry
            data=temp1->data*temp2->data+c;
            // Store the first partial product separately
            if(n==0)
            {
                insert_first(&headR1,&tailR1,data % 10);
            }
            // Store the remaining partial products in the second list
            else
            {
                insert_first(&headR2,&tailR2,data % 10);
            }
            // Calculate the carry for the next multiplication
            c=data/10;
            // Move to the previous digit of the first number
            temp1=temp1->prev;
        }
        // Store the final carry if it exists
        if(c!=0)
        {
            if(n==0)
            {
                insert_first(&headR1,&tailR1,c);
            }
            else
            {
                insert_first(&headR2, &tailR2, c);
            }
        }
        if(n!=0)
        {
            add(&headR1,&tailR1,&headR2,&tailR2,headR,tailR);
            // Delete the old temporary lists
            delete_list(&headR1,&tailR1);
            delete_list(&headR2,&tailR2);
            // Store the addition result as the new accumulated result
            headR1=*headR;
            tailR1=*tailR;
            // Reset the result list pointers
            *headR=NULL;
            *tailR=NULL;
        }
        // Move to the previous digit of the second number
        n++;
        temp2=temp2->prev;
    }
    // Store the final multiplication result
    *headR = headR1;
    *tailR = tailR1;

    // Remove leading zeroes from the result
    while (*headR != NULL && *headR != *tailR && (*headR)->data == 0)
    {
        dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }
}