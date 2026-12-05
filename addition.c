#include "apc.h"

BigInt add_abs(BigInt *a, BigInt *b)
{
    BigInt result = {NULL, NULL, 1};

    Dlist *p = a->tail;
    Dlist *q = b->tail;

    int carry = 0;
    int sum;

    while (p != NULL || q != NULL || carry != 0)
    {
        sum = carry;

        if (p != NULL)
        {
            sum += p->data;
            p = p->prev;
        }

        if (q != NULL)
        {
            sum += q->data;
            q = q->prev;
        }

        insert_first(&result.head, &result.tail, sum % 10);

        carry = sum / 10;
    }

    return result;
}

BigInt addition(BigInt *a, BigInt *b)
{
    BigInt result;
    int cmp;

    if (a->sign == b->sign)
    {
        result = add_abs(a, b);
        result.sign = a->sign;
    }
    else
    {
        cmp = compare_abs(a, b);

        if (cmp == 0)
        {
            result.head = NULL;
            result.tail = NULL;
            result.sign = 1;

            insert_first(&result.head, &result.tail, 0);
        }
        else if (cmp > 0)
        {
            result = sub_abs(a, b);
            result.sign = a->sign;
        }
        else
        {
            result = sub_abs(b, a);
            result.sign = b->sign;
        }
    }

    remove_zeros(&result);

    return result;
}