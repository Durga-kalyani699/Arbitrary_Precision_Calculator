#ifndef apc_h
#define apc_h

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define LIST_EMPTY -1;
#define SUCCESS 1;
#define FAILURE 0;

typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
}dlist;

int check(char *str);

int insert_first(dlist **head,dlist **tail,int data);
int insert_last(dlist **head1,dlist **tail1,int data);
int print_list(dlist *head,dlist *tail,int sign);
int delete_list(dlist **head, dlist **tail);
int delete_first(dlist **head, dlist **tail);

int list_compare(dlist **head1,dlist **head2);

void add(dlist **head1,dlist **tail1,dlist **head2,dlist **tail2,dlist **headR,dlist **tailR);
void sub(dlist **head1,dlist **tail1,dlist **head2,dlist **tail2,dlist **headR,dlist **tailR);
int subtract(dlist **head1,dlist **tail1,dlist **head2,dlist **tail2,dlist **headR,dlist **tailR);
void multiply(dlist **head1,dlist **tail1,dlist **head2,dlist **tail2,dlist **headR,dlist **tailR);
void divide(dlist **head1,dlist **tail1,dlist **head2,dlist **tail2,dlist **headR,dlist **tailR);

#endif