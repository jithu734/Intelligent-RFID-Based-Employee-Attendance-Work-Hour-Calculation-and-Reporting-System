/*
 * FILE   : data_stor.c
 * PURPOSE: Employee database file (EMP_DATA_BASE)
 *
 * WORKING FLOW:
 *   1. read_data() loads the file into a linked list at start.
 *   2. load_data() saves the list (.tmp file, then rename).
 *   3. show_users() prints the list.
 */
#include <stdio.h>
#include <stdlib.h>
#include "uart.h"

/* File -> linked list */
EMP *read_data()
{
    FILE *fd;
    EMP *head = NULL;
    EMP *ptr = NULL;
    EMP *new_node;

    fd = fopen("EMP_DATA_BASE", "r");

    if(fd == NULL)
    {
        return NULL;
    }

    while(1)
    {
        new_node = malloc(sizeof(EMP));

        if(new_node == NULL)
        {
            break;
        }

        if(fscanf(fd, "%19s %8s %9s %5s %5s %5s %d",
                  new_node->emp_name,
                  new_node->card_id,
                  new_node->emp_id,
                  new_node->in_time,
                  new_node->out_time,
                  new_node->total_time,
                  &new_node->states) != 7)
        {
            free(new_node);
            break;
        }

        new_node->head = NULL;

        if(head == NULL)
        {
            head = new_node;
        }
        else
        {
            ptr->head = new_node;
        }

        ptr = new_node;
    }

    fclose(fd);

    return head;
}

/* Linked list -> file */
void load_data(EMP *ptr)
{
    FILE *fd;

    fd = fopen("EMP_DATA_BASE.tmp", "w");

    if(fd == NULL)
    {
        printf("EMP_DATA_BASE not open\n");
        return;
    }

    while(ptr != NULL)
    {

             if(ptr->card_id[0]=='0')
               {
                ptr->card_id[0]='1';
               }
        fprintf(fd, "%s %s %s %s %s %s %d\n",
                ptr->emp_name,
               ptr->card_id,
                ptr->emp_id,
                ptr->in_time,
                ptr->out_time,
                ptr->total_time,
                ptr->states);

        ptr = ptr->head;
    }

    fclose(fd);

    if(rename("EMP_DATA_BASE.tmp", "EMP_DATA_BASE") != 0)
    {
        printf("EMP_DATA_BASE update failed\n");
    }
}

/* Print all users */
void show_users(EMP *ptr)
{
    printf("\n%-20s %-9s %-10s %-6s %-6s %-6s %s\n",
           "NAME", "CARD", "EMP_ID", "IN", "OUT", "TOTAL", "STATE");
    while(ptr != NULL)
    {
        printf("%-20s %-9s %-10s %-6s %-6s %-6s %s\n",
               ptr->emp_name, ptr->card_id, ptr->emp_id,
               ptr->in_time, ptr->out_time, ptr->total_time,
               ptr->states ? "IN" : "OUT");
        ptr = ptr->head;
    }
    printf("\n");
}
