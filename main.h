#ifndef MAIN_H
#define MAIN_H
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define SUCCESS 1
#define FAILURE 0

typedef struct node
{
	int data;
	struct node *prev;
	struct node *next;
}Dlist;
int createlist(char arr[],Dlist **head1,Dlist **tail1);
int addition(Dlist *tail1,Dlist *tail2,Dlist **headr,Dlist **tailr);
void print_result(Dlist *head);
int compare_list(Dlist *head,Dlist *taril);
int subtraction(Dlist *tail1,Dlist *tail2,Dlist **head,Dlist **tail);
int Multiplication(Dlist *tail1,Dlist *tail2,Dlist **headr,Dlist **tailr);
int delete_list(Dlist **head,Dlist **tail);
int insert_first(Dlist **headm2,Dlist **tailm2,int data);
int division(Dlist *tail1,Dlist *tail2,Dlist **headr,Dlist **tailr);
int insert_last(Dlist **headm2,Dlist **tailm2,int value);
void remove_leading_zeros(Dlist **head, Dlist **tail);
int  isvalidate_operand(char *ch);
int isvalidate_operator(char *ch);
#endif