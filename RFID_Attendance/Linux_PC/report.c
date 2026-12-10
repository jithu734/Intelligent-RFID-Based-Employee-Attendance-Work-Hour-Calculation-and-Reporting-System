/*
 * FILE   : report.c
 * PURPOSE: Attendance log and daily / monthly reports
 *
 * WORKING FLOW:
 *   1. log_session() adds one line to attendance_log.csv on every OUT.
 *   2. collect() totals the matching lines per employee.
 *   3. print_report() shows the table, report_menu() takes the input.
 */
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdio_ext.h>
#include "uart.h"

extern char rtc_date[11];

#define MAX_EMP 200

/* Total of one employee */
typedef struct
{
    char card_id[9];
    char emp_id[10];
    char emp_name[20];
    int  mins;
    int  sessions;
}SUM;

/* Save one finished session */
void log_session(EMP *ptr,int session_min)
{
    FILE *fd;
    char date[16];
    time_t now=time(NULL);

    fd=fopen(LOG_FILE,"a");
    if(fd==NULL)
    {
        printf("log file not open\n");
        return;
    }
    strftime(date,sizeof(date),"%d-%m-%Y",localtime(&now));
    if(strlen(rtc_date)==10)
    {
        strcpy(date,rtc_date);
        date[2]='-';
        date[5]='-';
    }
    fseek(fd,0,SEEK_END);
    if(ftell(fd)==0)
        fputs("DATE,CARD_ID,EMP_ID,NAME,IN,OUT,DURATION\n",fd);
    fprintf(fd,"%s,%s,%s,%s,%s,%s,%02d:%02d\n",date,ptr->card_id,ptr->emp_id,
            ptr->emp_name,ptr->in_time,ptr->out_time,session_min/60,session_min%60);
    fclose(fd);
}

/* Add up sessions for a date or month */
static int collect(const char *key,int monthly,SUM *tab)
{
    FILE *fd=fopen(LOG_FILE,"r");
    char line[128],date[16],card[16],id[16],name[32],in[8],out[8],dur[8];
    int n=0,i,mins;

    if(fd==NULL)
        return 0;
    while(fgets(line,sizeof(line),fd)!=NULL)
    {
        if(sscanf(line,"%10[^,],%8[^,],%9[^,],%19[^,],%5[^,],%5[^,],%5s",
                  date,card,id,name,in,out,dur)!=7)
            continue;
        if(strlen(dur)!=5 || dur[2]!=':')
            continue;
        if(monthly)
        {
            if(strncmp(date+3,key,7)!=0)
                continue;
        }
        else if(strcmp(date,key)!=0)
            continue;

        mins=((dur[0]-'0')*10+(dur[1]-'0'))*60+(dur[3]-'0')*10+(dur[4]-'0');
        for(i=0;i<n;i++)
            if(strcmp(tab[i].card_id,card)==0 && strcmp(tab[i].emp_id,id)==0)
                break;
        if(i==n)
        {
            if(n>=MAX_EMP)
                continue;
            strcpy(tab[n].card_id,card);
            strcpy(tab[n].emp_id,id);
            strcpy(tab[n].emp_name,name);
            tab[n].mins=0;
            tab[n].sessions=0;
            n++;
        }
        tab[i].mins+=mins;
        tab[i].sessions++;
    }
    fclose(fd);
    return n;
}

/* Print the report table */
static void print_report(const char *title,const char *key,int monthly)
{
    SUM tab[MAX_EMP];
    int n,i,grand=0;

    n=collect(key,monthly,tab);
    printf("\n%s : %s\n",title,key);
    printf("%-20s %-9s %-10s %-9s %s\n","NAME","CARD","EMP_ID","SESSIONS","TOTAL HOURS");
    printf("------------------------------------------------------------------\n");
    if(n==0)
        printf("no records\n");
    for(i=0;i<n;i++)
    {
        printf("%-20s %-9s %-10s %-9d %d:%02d\n",tab[i].emp_name,tab[i].card_id,
               tab[i].emp_id,tab[i].sessions,tab[i].mins/60,tab[i].mins%60);
        grand+=tab[i].mins;
    }
    printf("------------------------------------------------------------------\n");
    printf("%-20s %-9s %-10s %-9s %d:%02d\n\n","ALL EMPLOYEES","","","",grand/60,grand%60);
}

/* Report menu */
void report_menu(void)
{
    char ch,key[32];
    int d,m,y;
    time_t now;
    struct tm *tmv;

    while(1)
    {
        printf("1->daily report\n2->monthly report\nq->back\n:-");
        __fpurge(stdin);
        if(scanf("%c",&ch)!=1)
            return;
        now=time(NULL);
        tmv=localtime(&now);
        switch(ch)
        {
            case '1':
                printf("enter date DD-MM-YYYY (0 = today):-");
                if(scanf("%15s",key)!=1)
                    return;
                if(strcmp(key,"0")==0)
                    strftime(key,sizeof(key),"%d-%m-%Y",tmv);
                if(sscanf(key,"%2d-%2d-%4d",&d,&m,&y)!=3 || strlen(key)!=10 || m<1 || m>12 || d<1 || d>31)
                    printf("wrong date\n");
                else
                    print_report("DAILY REPORT",key,0);
                break;
            case '2':
                printf("enter month MM-YYYY (0 = this month):-");
                if(scanf("%15s",key)!=1)
                    return;
                if(strcmp(key,"0")==0)
                    strftime(key,sizeof(key),"%m-%Y",tmv);
                if(sscanf(key,"%2d-%4d",&m,&y)!=2 || strlen(key)!=7 || m<1 || m>12)
                    printf("wrong month\n");
                else
                    print_report("MONTHLY REPORT",key,1);
                break;
            case 'q':
            case 'Q':
                return;
            default:
                printf("wrong choice try again\n");
        }
    }
}
