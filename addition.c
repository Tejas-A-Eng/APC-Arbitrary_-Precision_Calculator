#include "main.h"

int addition(Dl **head1, Dl **tail1, Dl **head2, Dl **tail2, Dl **result_head, Dl **result_tail)
{
    Dl *temp1 = *tail1;
    Dl *temp2 = *tail2;
    int carry = 0;

    while(temp1 != NULL || temp2 != NULL || carry != 0)
    {
        
        if(temp1 != NULL && temp2 != NULL)
        {
            int sum = temp1 -> data + temp2 -> data + carry;
        
            dl_insert_first(result_head , result_tail, sum % 10);

            carry = sum / 10;

        }
        else if(temp1 != NULL)
        {
            int sum = temp1 -> data + carry;
        
            dl_insert_first(result_head , result_tail, sum % 10);

            carry = sum / 10;
        }
        else if(temp2 != NULL)
        {
            int sum = temp2 -> data + carry;
        
            dl_insert_first(result_head , result_tail, sum % 10);

            carry = sum / 10;
        }
        else if (carry != 0)
        {
            dl_insert_first(result_head , result_tail, carry);

            carry = 0;
        }
        if(temp1 != NULL)
        {
            temp1 = temp1->prev;
        }

        if(temp2 != NULL)
        {
            temp2 = temp2->prev;
        }
    }

    return SUCCESS ;
}