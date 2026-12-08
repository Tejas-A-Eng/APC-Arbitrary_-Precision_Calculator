#include "main.h"


int multiplication(Dl **head1, Dl **tail1, Dl **head2, Dl **tail2, Dl **result_head, Dl **result_tail)
{

    Dl *r1_head = NULL, *r1_tail = NULL;
    Dl *r2_head = NULL, *r2_tail = NULL;
    Dl *r3_head = NULL, *r3_tail = NULL;

    Dl *temp2 = *tail2;
    int node_count = 0;
    

    while(temp2 != NULL)
    {
        Dl *temp1 = *tail1;
        int carry = 0;
        while(temp1 != NULL)
        {
            
            int mul = temp1->data * temp2->data + carry;
            dl_insert_first(&r2_head , &r2_tail, mul % 10);
            carry = mul / 10;
        
            // move the pointers 
            if(temp1 != NULL)
            {
                temp1 = temp1->prev;
            }
            
        }

        if(carry != 0)
        {
            dl_insert_first(&r2_head ,&r2_tail , carry);
            carry = 0;
        }

        if (node_count > 0)
        {
            int position = node_count;
            while(position)
            {
                dl_insert_last(&r2_head ,&r2_tail ,0);
                position--;
            }
        }

        if(r1_head == NULL)
        {
            copy_list(r2_head, &r1_head, &r1_tail);
            dl_delete_list(&r2_head, &r2_tail);
        }
        else
        {
            addition(&r1_head, &r1_tail, &r2_head, &r2_tail, &r3_head, &r3_tail);
            dl_delete_list(&r1_head, &r1_tail);
            copy_list(r3_head, &r1_head, &r1_tail);
            dl_delete_list(&r3_head, &r3_tail);
            dl_delete_list(&r2_head, &r2_tail);
        }

        if(temp2 != NULL)
        {
            temp2 = temp2->prev;
        }   
        node_count ++ ;
    }

    copy_list(r1_head , result_head, result_tail);
    dl_delete_list(&r1_head, &r1_tail);
    
    while((*result_head)->data == 0 && (*result_head)->next != NULL)
    {
        dl_delete_first(result_head, result_tail);
    }

    return SUCCESS ;
}