#include "apc.h"

BigInt sub_abs(BigInt *a, BigInt *b)
{
    BigInt result = {NULL, NULL, 1};

    Dlist *p = a->tail;
    Dlist *q = b->tail;

    int borrow = 0;
    int diff;

    while (p != NULL)
    {
        diff = p->data - borrow;

        if (q != NULL)
        {
            diff -= q->data;
            q = q->prev;
        }

        borrow = 0;

        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }

        insert_first(&result.head, &result.tail, diff);

        p = p->prev;
    }

    remove_zeros(&result);

    return result;
}

BigInt subtraction(BigInt *a, BigInt *b)
{
    BigInt temp = *b;

    temp.sign = -temp.sign;

    return addition(a, &temp);
}