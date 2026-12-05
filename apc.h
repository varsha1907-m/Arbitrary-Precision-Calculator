#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} Dlist;

typedef struct
{
    Dlist *head;
    Dlist *tail;
    int sign;
} BigInt;

int insert_first(Dlist **head, Dlist **tail, int data);
int insert_last(Dlist **head, Dlist **tail, int data);

void delete_list(Dlist **head, Dlist **tail);
void remove_zeros(BigInt *num);

int read_number(BigInt *num, char *str);
void print_number(BigInt *num);

int compare_abs(BigInt *a, BigInt *b);

BigInt add_abs(BigInt *a, BigInt *b);
BigInt sub_abs(BigInt *a, BigInt *b);

BigInt addition(BigInt *a, BigInt *b);
BigInt subtraction(BigInt *a, BigInt *b);
BigInt multiplication(BigInt *a, BigInt *b);
BigInt division(BigInt *a, BigInt *b);

#endif