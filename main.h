#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 10
#define FAILURE 11

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} Dl;

// DLL functions
int dl_insert_first(Dl **head, Dl **tail, int data);
int dl_insert_last(Dl **head, Dl **tail, int data);
int dl_delete_list(Dl **head, Dl **tail);
int dl_delete_first(Dl **head, Dl **tail);
int copy_list(Dl *head, Dl **copy_head, Dl **copy_tail);
void print_list(Dl *head);

// Operand functions
int validate(char *num1, char *num2);
void normalize(char *num);
int digit_to_list(char *num, Dl **head, Dl **tail);

// Arithmetic functions
int addition(Dl **head1, Dl **tail1, Dl **head2, Dl **tail2, Dl **result_head, Dl **result_tail);
int subtraction(Dl **head1, Dl **tail1, Dl **head2, Dl **tail2, Dl **result_head, Dl **result_tail);
int multiplication(Dl **head1, Dl **tail1, Dl **head2, Dl **tail2, Dl **result_head, Dl **result_tail);
int division(Dl **head1, Dl **tail1, Dl **head2, Dl **tail2, Dl **result_head, Dl **result_tail);

#endif