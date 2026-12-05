#include "apc.h"

static BigInt multiply_digit(BigInt *a, int digit)
{
    BigInt result = {NULL, NULL, 1};

    Dlist *p = a->tail;

    int carry = 0;
    int product;

    while (p != NULL)
    {
        product = (p->data * digit) + carry;

        insert_first(&result.head, &result.tail, product % 10);

        carry = product / 10;

        p = p->prev;
    }

    while (carry != 0)
    {
        insert_first(&result.head, &result.tail, carry % 10);
        carry = carry / 10;
    }

    if (result.head == NULL)
        insert_first(&result.head, &result.tail, 0);

    remove_zeros(&result);

    return result;
}

BigInt multiplication(BigInt *a, BigInt *b)
{
    BigInt result = {NULL, NULL, 1};
    BigInt partial;
    BigInt temp;

    Dlist *p = b->tail;

    int zeros = 0;
    int i;

    insert_first(&result.head, &result.tail, 0);

    while (p != NULL)
    {
        partial = multiply_digit(a, p->data);

        for (i = 0; i < zeros; i++)
        {
            insert_last(&partial.head, &partial.tail, 0);
        }

        temp = add_abs(&result, &partial);

        delete_list(&result.head, &result.tail);
        delete_list(&partial.head, &partial.tail);

        result = temp;

        zeros++;
        p = p->prev;
    }

    result.sign = a->sign * b->sign;

    remove_zeros(&result);

    return result;
}