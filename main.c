#include "apc.h"

/*
APC Project Documentation

Project Title: Arbitrary Precision Calculator using Doubly Linked List

Submitted By:

Name: K.Durga Kalyani

Start Date:27/8/2026

End Date:5/9/2026

Introduction :

This project implements an Arbitrary Precision Calculator (APC) in C.
It performs arithmetic operations on very large integers that cannot be
stored using normal C data types such as int, float, or long long.

The project uses a Doubly Linked List (DLL) to store each digit of a
number in a separate node.

For example, the number 123456789012 is stored as:

head -> 1 <-> 2 <-> 3 <-> 4 <-> 5 <-> 6 <-> 7 <-> 8 <-> 9 <-> 0 <-> 1 <-> 2 <- Tail

This allows the program to perform calculations on numbers much larger
than the limits of standard C integer data types.

Goal :

The main goal of the APC project is to implement arithmetic operations
on large integers using linked lists instead of built-in integer data
types.

The project demonstrates concepts such as:

* Doubly linked lists
* Dynamic memory allocation
* Pointer manipulation
* Traversing linked lists
* Arithmetic operations
* Command-line arguments
* Modular programming

Suppose if we want to calculate:

```
12345678901234567890 + 98765432109876543210
```

A normal int or long long variable may not be able to store these values.
Therefore, each digit is stored separately in a doubly linked list and
the arithmetic operation is performed digit by digit.

Usage :

```
Addition:
    ./a.out 12345 + 67890

Subtraction:
    ./a.out 12345 - 6789

Multiplication:
    ./a.out 12345 x 678

Division:
    ./a.out 12345 / 5
```

Modules :

* apc.h :
  Contains structure declarations, function prototypes,
  macros, and required header files.

* main.c :
  Entry point of the program.
  Reads command-line arguments and identifies the required
  arithmetic operation.

* addition.c :
  Implements addition of two large numbers using doubly
  linked lists.

* subtraction.c :
  Implements subtraction of two large numbers.
  Functions include:
  * subtract
  * sub

* multiplication.c :
  Implements multiplication using the multiplication method
  similar to manual multiplication.

* division.c :
  Implements division of large numbers using the long
  division approach.

Workflow :

Input:
- Read operands and arithmetic operator from command-line arguments.
- Validate the input.
- Identify positive and negative numbers.
- Convert each operand into a doubly linked list.
- Store every digit in a separate node.

Operation:
- Select the required arithmetic operation.
- Traverse the linked lists from the appropriate direction.
- Perform the operation digit by digit.
- Handle carry or borrow whenever required.
- Store the result in another doubly linked list.

Output:
- Store the final result in the result list.
- Remove unnecessary leading zeroes.
- Handle the sign of the result.
- Display the result to the user.

Addition :

Addition is performed from the least significant digit to the most
significant digit.

Example:

```
    1234
  \+ 5678
  ------
    6912
```

The lists are traversed from tail to head using the prev pointer.
Carry is maintained during every addition.

Subtraction :

Subtraction is performed from the least significant digit to the most
significant digit.

Example:

```
    5678
  - 1234
  ------
    4444
```

Borrow is maintained whenever the digit of the first operand is smaller
than the digit of the second operand.

Before subtraction, the two numbers are compared to determine which
operand is larger.

Multiplication :

Multiplication is performed using partial products.

Example:

```
      1234
    x  123
    ------
      3702
     24680
    123400
    -------
    151782
```

Each digit of the second operand is multiplied with every digit of the
first operand. The partial products are shifted according to their
position and then added together.

Division :

Division is performed using the long division technique.

The dividend is processed digit by digit. A temporary remainder is
maintained and compared with the divisor.

The divisor is repeatedly subtracted from the current remainder to
determine each quotient digit.

Example:

```
    100000000000 / 10

    Result = 10000000000
```

This approach allows division of numbers that are much larger than the
range of standard integer data types.

Linked List Representation :

Each digit is stored in a node of a doubly linked list.

Example:

Number = 12345

head -> 1 <-> 2 <-> 3 <-> 4 <-> 5 <- Tail

Each node contains:

```
prev
data
next
```

The prev pointer allows traversal from right to left, which is useful
for addition, subtraction, and multiplication.

Key Points :

* Supports arithmetic operations on very large integers.
* Uses Doubly Linked Lists for arbitrary precision.
* Does not depend on the size limits of int or long long.
* Uses dynamic memory allocation.
* Handles carry and borrow operations.
* Supports addition, subtraction, multiplication, and division.
* Handles positive and negative operands.
* Removes unnecessary leading zeroes from results.
* Uses separate functions for each operation.
* Demonstrates modular programming in C.
* Uses pointers extensively for linked-list manipulation.

Advantages :

* Can process numbers much larger than standard C integer limits.
* Demonstrates practical use of dynamic data structures.
* Operations are implemented manually without relying on built-in
  large-number libraries.
* Provides a good understanding of pointers and linked lists.

Conclusion :

The APC project demonstrates how arbitrary precision arithmetic can be
implemented in C using doubly linked lists.

Instead of storing an entire number in a single variable, each digit is
stored in an individual node. Arithmetic operations are then performed
digit by digit, similar to manual calculations.

This project provides practical experience with C programming,
pointers, dynamic memory allocation, doubly linked lists, modular
programming, and arithmetic algorithms.
*/


int main(int argc, char** argv)
{
    // Stops the program if input data is invalid
    if(argc!=4)
    {
        printf("INFO : Invalid number of arguments\n");
        return 0;
    }

    char *str1=argv[1],*opr=argv[2],*str2=argv[3];

    /* Declare the pointers */
    dlist *head1=NULL;
    dlist *tail1=NULL;

    dlist *head2=NULL;
    dlist *tail2=NULL;

    dlist *headR=NULL;
    dlist *tailR=NULL;

    // Check if the operands are valid
    int info1=check(str1);
    int info2=check(str2);
    if(info1==0 && info2==0)
    {
        printf("INFO : Both Operands are Invalid !\n");
        return 0;
    }
    else if(info1==0 && info2!=0)
    {
        printf("INFO : First Operand is Invalid !\n");
        return 0;
    }
    else if(info1!=0 && info2==0)
    {
        printf("INFO : Second Operand is Invalid !\n");
        return 0;
    }

    // Check if the operation is valid
    if(strlen(opr)!=1)
    {
        printf("INFO : Invalid Operation !\n");
        return 0;
    }
    else if(opr[0]!='+' && opr[0]!='-' && opr[0]!='x' && opr[0]!='/')
    {
        printf("INFO : Invalid Operation !\n");
        return 0;
    }

    int sign_1=0; // Store's the sign of first operand
    int sign_2=0; // Store's the sign of second operand
    int sign=0;   // Store's the sign of result

    // Check if the operands are positive or negative 
    int data,i=0;
    if(str1[0]=='-')
    {
        sign_1=1;
        i++;
    }
    if(str1[0]=='+')
    {
        sign_1=2;
        i++;
    }
    while(str1[i]!='\0')
    {
        data=str1[i]-'0';
        insert_last(&head1,&tail1,data);
        i++;
    }
    printf("List of first operand :\n");
    print_list(head1,tail1,sign_1);

    i=0;
    if(str2[0]=='-')
    {
        sign_2=1;
        i++;
    }
    if(str2[0]=='+')
    {
        sign_2=2;
        i++;
    }
    while(str2[i]!='\0')
    {
        data=str2[i]-'0';
        insert_last(&head2,&tail2,data);
        i++;
    }
    printf("List of second operand :\n");
    print_list(head2,tail2,sign_2);

    switch (opr[0])
    {
        case '+':
        {
            /* call the function to perform the addition operation */
            printf("INFO : Operation is Addition\n");
            if(sign_1 != 1 && sign_2==1)
            {
            sign=subtract(&head1,&tail1,&head2,&tail2,&headR,&tailR);
            }
            else if(sign_1==1 && sign_2 != 1)
            {
            sign=subtract(&head2,&tail2,&head1,&tail1,&headR,&tailR);
            }
            else
            {
            add(&head1,&tail1,&head2,&tail2,&headR,&tailR);
            sign=sign_1;
            }
            print_list(headR,tailR,sign);
            break;
        }
        case '-':
        {
            /* call the function to perform the subtraction operation */
            printf("INFO : Operation is Subtraction\n");
            if(sign_1 != 1 && sign_2==1)
            {
            add(&head1,&tail1,&head2,&tail2,&headR,&tailR);
            sign=2;
            }
            else if(sign_1 == 1 && sign_2!=1)
            {
            add(&head1,&tail1,&head2,&tail2,&headR,&tailR);
            sign=1;
            }
            else if(sign_1 == 1 && sign_2==1)
            {
            sign=subtract(&head2,&tail2,&head1,&tail1,&headR,&tailR);
            }
            else
            {
            sign=subtract(&head1,&tail1,&head2,&tail2,&headR,&tailR);
            }
            print_list(headR,tailR,sign);
            break;
        }
        case 'x':
        {
            /* call the function to perform the multiplication operation */
            printf("INFO : Operation is Multiplication\n");
            if(sign_1==sign_2)
            {
                sign=2;
            }
            else
            {
                sign=1;
            }
            multiply(&head1,&tail1,&head2,&tail2,&headR,&tailR);
            print_list(headR,tailR,sign);
            break;
        }
        case '/':
        {
            /* call the function to perform the division operation */
            printf("INFO : Operation is Division\n");
            if(sign_1==sign_2)
            {
                sign=2;
            }
            else
            {
                sign=1;
            }
            divide(&head1,&tail1,&head2,&tail2,&headR,&tailR);
            print_list(headR,tailR,sign);
            break;
        }
        default:
        {
            printf("INFO : Invalid Operation!\n");
        }
    }
}

// Operation to delete the list
int delete_list(dlist **head, dlist **tail)
{
    if(*head==NULL)
    {
        return FAILURE;
    }
    while(*head != NULL)
    {
        delete_first(head,tail);
    }
    return SUCCESS;
}
int delete_first(dlist **head, dlist **tail)
{
    if(*head == NULL)
    {
        return FAILURE;
    }
    if(*head == *tail)
    {
        free(*head);
        
        *head=NULL;
        *tail=NULL;
    }
    else
    {
        dlist *temp=*head;
        *head=(*head)->next;
        (*head)->prev=NULL;
        free(temp);
    }
    return SUCCESS;
}

// Operation to compare two lists
int list_compare(dlist **head1,dlist **head2)
{
    dlist *temp1=*head1;
    dlist *temp2=*head2;
    int list1_count=0;
    int list2_count=0;
    while(temp1)
    {
        list1_count++;
        temp1=temp1->next;
    }
    while(temp2)
    {
        list2_count++;
        temp2=temp2->next;
    }

    if(list1_count > list2_count)
    return 1;
    else if(list1_count < list2_count)
    return -1;


    temp1=*head1;
    temp2=*head2;
    while(temp1)
    {
        if(temp1->data > temp2->data)
        return 1;
        else if(temp1->data < temp2->data)
        return -1;
        else
        {
            temp1=temp1->next;
            temp2=temp2->next;
        }
    }
    return 0;
}

// Operation to check the operand's sign
int check(char *str)
{
    int i=0;
    if(str[0]=='\0')
    {
        return 0;
    }
    if(str[0] == '-' || str[0] == '+')
    {
        i = 1;
        if(str[1] == '\0') 
            return 0;
    }
    while(str[i]!='\0')
    {
        if(str[i]<48 || str[i]>57)
        {
            return 0;
        }
        i++;
    }
    return 1;
}

// Operation to insert data in list
int insert_first(dlist **head,dlist **tail,int data)
{
    dlist *new =malloc(sizeof(dlist));
    if(new==NULL)
    {
        return FAILURE;
    }
    new->data=data;
    if(*head==NULL && *tail==NULL)
    {
        new->prev=NULL;
        new->next=NULL;
        *tail=new;
        *head=new;
        return SUCCESS;
    }
    new->prev=NULL;
    new->next=*head;
    (*head)->prev=new;
    *head=new;
    return SUCCESS;
}
int insert_last(dlist **head, dlist **tail, int data)
{
    dlist *new =malloc(sizeof(dlist));
    if(new == NULL)
    {
        return FAILURE;
    }
    new->data=data;
    new->next=NULL;
    if(*head==NULL)
    {
        new->prev=NULL;
        *tail=new;
        *head=new;
        return SUCCESS;
    }
    else
    {
    new->prev=*tail;
    (*tail)->next=new;
    *tail=new;
    return SUCCESS;
    }  
}

// Operation to print the data in list
int print_list(dlist *head,dlist *tail,int sign)
{
    if(head==NULL && tail==NULL)
    return LIST_EMPTY;
    printf("head -> ");
    if(sign==1)
    {
        printf("- <-> ");
    }
    while (head)		
	{
        printf("%d <-", head -> data);
		head = head -> next;
		if (head)
		printf("> ");
	}
    printf(" Tail\n");
    return SUCCESS;
}