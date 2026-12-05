#include "apc.h"

int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;
}

int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*tail == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }

    return SUCCESS;
}

void delete_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    *tail = NULL;
}

void remove_zeros(BigInt *num)
{
    while (num->head != NULL &&
           num->head != num->tail &&
           num->head->data == 0)
    {
        Dlist *temp = num->head;

        num->head = num->head->next;
        num->head->prev = NULL;

        free(temp);
    }

    if (num->head == NULL ||
        (num->head == num->tail && num->head->data == 0))
    {
        num->sign = 1;
    }
}

int read_number(BigInt *num, char *str)
{
    int i = 0;

    num->head = NULL;
    num->tail = NULL;
    num->sign = 1;

    if (str[i] == '-' || str[i] == '+')
    {
        if (str[i] == '-')
            num->sign = -1;

        i++;
    }

    if (str[i] == '\0')
        return FAILURE;

    while (str[i] != '\0')
    {
        if (str[i] < '0' || str[i] > '9')
        {
            delete_list(&num->head, &num->tail);
            num->sign = 1;
            return FAILURE;
        }

        if (insert_last(&num->head, &num->tail, str[i] - '0') == FAILURE)
        {
            delete_list(&num->head, &num->tail);
            num->sign = 1;
            return FAILURE;
        }

        i++;
    }

    remove_zeros(num);

    return SUCCESS;
}

void print_number(BigInt *num)
{
    Dlist *temp = num->head;
    Dlist *count_temp = num->head;

    int count = 0;
    int position = 0;

    while (count_temp != NULL)
    {
        count++;
        count_temp = count_temp->next;
    }

    if (num->sign == -1)
        printf("-");

    while (temp != NULL)
    {
        if (position != 0 && (count - position) % 3 == 0)
            printf(",");

        printf("%d", temp->data);

        temp = temp->next;
        position++;
    }
}

int compare_abs(BigInt *a, BigInt *b)
{
    Dlist *p = a->head;
    Dlist *q = b->head;

    int count_a = 0;
    int count_b = 0;

    while (p != NULL)
    {
        count_a++;
        p = p->next;
    }

    while (q != NULL)
    {
        count_b++;
        q = q->next;
    }

    if (count_a > count_b)
        return 1;

    if (count_a < count_b)
        return -1;

    p = a->head;
    q = b->head;

    while (p != NULL && q != NULL)
    {
        if (p->data > q->data)
            return 1;

        if (p->data < q->data)
            return -1;

        p = p->next;
        q = q->next;
    }

    return 0;
}