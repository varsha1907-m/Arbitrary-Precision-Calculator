#include "apc.h"

BigInt division(BigInt *a, BigInt *b)
{
    BigInt quotient = {NULL, NULL, 1};
    BigInt remainder = {NULL, NULL, 1};
    BigInt temp;

    Dlist *p = a->head;

    int digit;

    if (b->head == NULL ||
        (b->head == b->tail && b->head->data == 0))
    {
        return quotient;
    }

    while (p != NULL)
    {
        insert_last(&remainder.head, &remainder.tail, p->data);

        remove_zeros(&remainder);

        digit = 0;

        while (compare_abs(&remainder, b) >= 0)
        {
            temp = sub_abs(&remainder, b);

            delete_list(&remainder.head, &remainder.tail);

            remainder = temp;

            digit++;
        }

        insert_last(&quotient.head, &quotient.tail, digit);

        p = p->next;
    }

    quotient.sign = a->sign * b->sign;

    remove_zeros(&quotient);
    delete_list(&remainder.head, &remainder.tail);

    return quotient;
}