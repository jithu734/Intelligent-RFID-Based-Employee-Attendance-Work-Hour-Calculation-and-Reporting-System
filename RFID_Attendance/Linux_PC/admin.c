/*
 * FILE   : rfid_read_write.c
 * PURPOSE: Receive frames and admin operations
 *
 * WORKING FLOW:
 *   1. read_card() reads a 10 byte frame and replies 'r'.
 *   2. For a 'U' frame it also reads time and date.
 *   3. admin_menu() : add, delete, edit, report or quit.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include<stdio_ext.h>
#include"uart.h"
/* Received frame, time and date */
char card_rx[11];
char time_stamp[6];
char rtc_date[11];

/* Check HH:MM format */
static int valid_time(const char *s)
{
    if(strlen(s)!=5 || !isdigit((unsigned char)s[0]) || !isdigit((unsigned char)s[1]) ||
       s[2]!=':' || !isdigit((unsigned char)s[3]) || !isdigit((unsigned char)s[4]))
        return 0;
    if((s[0]-'0')*10+(s[1]-'0')>23 || (s[3]-'0')*10+(s[4]-'0')>59)
        return 0;
    return 1;
}

/* Read one frame from the controller */
char* read_card(int fd)
{
    int i,ch;
    while(1)
    {
        for(i=0;i<10;i++)
        {
            ch=serialGetchar(fd);
            if(ch<0)
                return NULL;
            card_rx[i]=(char)ch;
           printf("%c ",card_rx[i]);
        }
        printf("\n");
        card_rx[10]='\0';
        if(card_rx[9]=='$')
            break;
        serialFlush(fd);
    }
    serialPutchar(fd,'r');
    /* Employee frame : read time and date */
    if(*card_rx=='U')
    {
        for(i=0;i<5;i++)
        {
            ch=serialGetchar(fd);
            if(ch<0)
                return NULL;
            time_stamp[i]=(char)ch;
        }
        for(i=0;i<10;i++)
        {
            ch=serialGetchar(fd);
            if(ch<0)
                return NULL;
            rtc_date[i]=(ch=='/')?'_':(char)ch;
        }
        rtc_date[10]='\0';
    }
    time_stamp[5]='\0';
    return card_rx;
}
/* Admin menu on the terminal */
EMP* admin_menu(EMP *ptr,int fd)
{
    char choise;
    while(1)
    {
        printf("in Adime mode\n");
        printf("-------------\n");
        l:printf("a->add new card\nd->delete the card\ne->edit the card\nr->report\nq->exit the menu\n:-");
        __fpurge(stdin);
        scanf("%c",&choise);
        switch(choise)
        {
            /* Add card */
            case 'a':
            case 'A':
                serialPutchar(fd,'c');
                if(read_card(fd)==NULL)
                    return ptr;
                ptr=Add_card(card_rx+1,ptr);
                serialPutchar(fd,'a');
                break;

            /* Delete card */
            case 'd':
            case 'D':
                serialPutchar(fd,'c');
                if(read_card(fd)==NULL)
                    return ptr;
                ptr=delete_card(card_rx+1,ptr);
                serialPutchar(fd,'d');
                break;

            /* Edit card */
            case 'e':
            case 'E':
                serialPutchar(fd,'c');
                if(read_card(fd)==NULL)
                    return ptr;
                edit_card(card_rx+1,ptr);
                serialPutchar(fd,'e');
                break;

            /* Reports */
            case 'r':
            case 'R':
                report_menu();
                break;

            /* Quit admin mode */
            case 'q':
            case 'Q':
                serialPutchar(fd,'q');
                return ptr;

            default :printf("Invalid choice\n");
                serialPutchar(fd,'w');
                goto l;
        }
    }

}
/* Append a new employee to the list */
EMP* Add_card(char *id,EMP *ptr)
{
    EMP *temp,*stat=ptr,*check;

    strtok(id,"$");
    for(check=ptr;check!=NULL;check=check->head)
    {
        if(strncmp(check->card_id,id,8)==0)
        {
            printf("card already exists\n");
            return ptr;
        }
    }

    temp=malloc(sizeof(EMP));
    if(temp==NULL)
    {
        printf("no memory\n");
        return ptr;
    }

    strncpy(temp->card_id,id,8);
    temp->card_id[8]='\0';

    printf("Enter the employee ID:-");
    scanf("%9s",temp->emp_id);

    printf("Enter the employee name:-");
    scanf("%19s",temp->emp_name);
    strcpy(temp->in_time,"00:00");
    strcpy(temp->out_time,"00:00");
    strcpy(temp->total_time,"00:00");
    temp->states=0;
    temp->head=NULL;

    if(ptr==NULL)
    {
        stat=temp;
    }
    else
    {
        while(ptr->head!=NULL)
        {
            ptr=ptr->head;
        }
        ptr->head=temp;
    }
    printf("card_added successfully\n");
    return stat;
}
/* Remove an employee and mask the card in csv files */
EMP* delete_card(char * id,EMP *ptr)
{
    EMP *temp=NULL,*temp1;
    if(ptr==NULL)
    {
        printf("NO EMP DATA\n");
        return NULL;
    }
    temp1=ptr;
    strtok(id,"$");
    while(strcmp(id,ptr->card_id))
    {
        if(ptr->head==NULL)
        {
            printf("Emp card not found\n");
            return temp1;
        }
        temp=ptr;
        ptr=ptr->head;
    }
    if(temp1==ptr)
    {
        temp1=ptr->head;
    }
    else
    {
        temp->head=ptr->head;
    }
    mask_card_csv(ptr->card_id);
    free(ptr);
    printf("delete successfully\n");
    return temp1;
}
/* Change employee details */
void  edit_card(char *id,EMP *ptr)
{
    char ch;
    char buf[20];
    printf("------edit_mode-----\n");
    strtok(id,"$");
    if(ptr==NULL)
    {
        return;
    }
    while(strcmp(id,ptr->card_id))
    {
        if(ptr->head==NULL)
        {
            printf("card not found\n");
            return;
        }
        ptr=ptr->head;
    }

    while(1)
    {
        printf("E->chaing employee id\n I->chaing in time\n O->chaing out time\n C->chaing card_id\n N:-chaing employee name\nQ->exit\n:-");
        __fpurge(stdin);
        scanf("%c",&ch);
        switch(ch)
        {
            case 'e':
            case 'E':printf("old employee id :%s\n",ptr->emp_id);
                     printf("enter the new employee id\n");
                     scanf("%9s",ptr->emp_id);
                     printf("new employee id :%s\n",ptr->emp_id);
                     break;

            case 'i':
            case 'I':
                     printf("enter the in time (HH:MM)\n");
                     scanf("%19s",buf);
                     if(valid_time(buf))
                     {
                         strcpy(ptr->in_time,buf);
                         printf("in time updated\n");
                     }
                     else
                         printf("invalid time\n");
                     break;

            case 'o':
            case 'O':
                     printf("enter the OUT time (HH:MM)\n");
                     scanf("%19s",buf);
                     if(valid_time(buf))
                     {
                         strcpy(ptr->out_time,buf);
                         printf("OUT time updated\n");
                     }
                     else
                         printf("invalid time\n");
                     break;

            case 'c':
            case 'C':
                     printf("enter the new card num\n");
                     scanf("%8s",ptr->card_id);
                     printf("card  updated\n");
                     break;
            case 'N':
            case 'n':
                     printf("enter the employye name \n");
                     scanf("%19s",ptr->emp_name);
                     printf("employye name  updated\n");
                     break;

            case 'Q':
            case 'q':return;

            default :printf("wrong choice try again \n");
        }
    }
}
