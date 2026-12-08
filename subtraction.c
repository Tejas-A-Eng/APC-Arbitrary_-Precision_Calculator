#include "main.h"

int subtraction(Dl **head1, Dl **tail1, Dl **head2, Dl **tail2, Dl **result_head, Dl **result_tail)
{
    Dl *temp1 = *tail1;
    Dl *temp2 = *tail2;
    int borrow = 0;

    while(temp1 != NULL || temp2 != NULL || borrow != 0)
    {
        
        if(temp1 != NULL && temp2 != NULL)
        {
            int diff = (temp1 -> data) - (temp2 -> data) - borrow ;
            borrow = 0;
            if(diff < 0)
            {
                diff = diff + 10;
                borrow = 1;
            }
            dl_insert_first(result_head , result_tail, diff);
        }
        else if(temp1 != NULL)
        {
            int diff= (temp1 -> data) - borrow ;
            borrow = 0;
            if(diff < 0)
            {
                diff = diff + 10;
                borrow = 1;
            }
            dl_insert_first(result_head , result_tail, diff);
        }
        

        //Moving the pointers
        if(temp1 != NULL)
        {
            temp1 = temp1->prev;
        }
        if(temp2 != NULL)
        {
            temp2 = temp2->prev;
        }

    }

    while((*result_head) -> data == 0 && (*result_head) -> next != NULL)
    {
        dl_delete_first(result_head, result_tail);
    }

    return SUCCESS ;
}