
#include "main.h"

// Insert a node at the beginning
int dl_insert_first(Dl **head, Dl **tail, int data)
{
    Dl *new = malloc(sizeof(Dl));

    if(new == NULL)
    {
        return 0;
    }

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
        return 1;
    }

    new->next = *head;
    (*head)->prev = new;
    *head = new;

    return 1;
}

// Insert a node at the end
int dl_insert_last(Dl **head, Dl **tail, int data)
{
    Dl *new = malloc(sizeof(Dl));

    if(new == NULL)
    {
        return 0;
    }

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
        return 1;
    }

    new->prev = *tail;
    (*tail)->next = new;
    *tail = new;

    return 1;
}

// Delete the entire list
int dl_delete_list(Dl **head, Dl **tail)
{
    Dl *temp = *head;

    while(temp != NULL)
    {
        *head = temp->next;
        free(temp);
        temp = *head;
    }

    *tail = NULL;

    return 1;
}

// Delete the first node
int dl_delete_first(Dl **head, Dl **tail)
{
    //Check if the list is empty
    if(*head == NULL)
    {
        return 0;
    }

    Dl *temp = *head;

    //Check if only one node is present
    if(*head == *tail)
    {
        *head = NULL;
        *tail = NULL;
        free(temp);
        return 1;
    }

    //Move head to the next node
    *head = (*head)->next;
    (*head)->prev = NULL;

    free(temp);

    return 1;
}

// Display the list
void print_list(Dl *head)
{
    Dl *temp = head;

    while(temp != NULL)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

int copy_list(Dl *head, Dl **copy_head, Dl **copy_tail)
{
    Dl *temp = head;

    while(temp != NULL)
    {
        //Copy each node into the new list
        if(dl_insert_last(copy_head, copy_tail, temp->data) == 0)
        {
            return FAILURE;
        }
        temp = temp->next;
    }
    return SUCCESS;
}