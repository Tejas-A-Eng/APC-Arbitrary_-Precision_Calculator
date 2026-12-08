
#include "main.h"

//To compare the remainder with the divisor
static int compare_list(int *len1, int *len2, Dl *head1, Dl *head2)
{
    Dl *temp1 = head1;
    Dl *temp2 = head2;

    *len1 = 0;
    *len2 = 0;

    //To count the nodes in list 1
    while(temp1 != NULL)
    {
        (*len1)++;
        temp1 = temp1->next;
    }

    //To count the nodes in list 2
    while(temp2 != NULL)
    {
        (*len2)++;
        temp2 = temp2->next;
    }

    //To compare the lengths
    if(*len1 > *len2)
        return 1;

    if(*len1 < *len2)
        return -1;

    //To compare digits when lengths are equal
    temp1 = head1;
    temp2 = head2;

    while(temp1 != NULL && temp2 != NULL)
    {
        if(temp1->data > temp2->data)
            return 1;

        if(temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;
}

//To remove leading zeros from a list
void normalize_list(Dl **head, Dl **tail)
{
    while(*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
    {
        dl_delete_first(head, tail);
    }
}

int division(Dl **head1, Dl **tail1, Dl **head2, Dl **tail2,
             Dl **result_head, Dl **result_tail)
{
    Dl *quotient_head = NULL, *quotient_tail = NULL;
    Dl *remainder_head = NULL, *remainder_tail = NULL;
    Dl *r_head = NULL, *r_tail = NULL;

    int operand1_length = 0, operand2_length = 0;
    int quotient_digit = 0;

    Dl *temp = *head1;

    //To traverse the dividend
    while(temp != NULL)
    {
        //To remove zero before bringing down the next digit
        if(remainder_head != NULL && remainder_head->data == 0 &&
           remainder_head->next == NULL)
        {
            dl_delete_list(&remainder_head, &remainder_tail);
        }

        //To bring down the next digit
        dl_insert_last(&remainder_head, &remainder_tail, temp->data);

        //To remove unnecessary leading zeros
        normalize_list(&remainder_head, &remainder_tail);

        quotient_digit = 0;

        //To compare the remainder with the divisor
        while(compare_list(&operand1_length, &operand2_length,
                          remainder_head, *head2) >= 0)
        {
            //To subtract the divisor from the remainder
            subtraction(&remainder_head, &remainder_tail,
                        head2, tail2, &r_head, &r_tail);

            //To replace the old remainder with the subtraction result
            dl_delete_list(&remainder_head, &remainder_tail);

            remainder_head = r_head;
            remainder_tail = r_tail;

            r_head = NULL;
            r_tail = NULL;

            quotient_digit++;
        }

        //To insert the quotient digit
        dl_insert_last(&quotient_head, &quotient_tail, quotient_digit);

        temp = temp->next;
    }

    //To remove leading zeros from the quotient
    normalize_list(&quotient_head, &quotient_tail);

    //To transfer the quotient to the result list
    *result_head = quotient_head;
    *result_tail = quotient_tail;

    //To free the remainder list
    dl_delete_list(&remainder_head, &remainder_tail);

    return SUCCESS;
}
