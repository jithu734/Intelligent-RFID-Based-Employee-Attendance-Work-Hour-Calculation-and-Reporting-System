/*
 * FILE   : usear_rfid.c
 * PURPOSE: Attendance : IN / OUT, total time and daily csv file
 *
 * WORKING FLOW:
 *   1. user_data() finds the employee of the scanned card.
 *   2. State OUT -> record IN, state IN -> record OUT and add the duration.
 *   3. Reply : i=IN, o=OUT, n=not found, d=duplicate, f=4 sessions used.
 *   4. Update the line in DD_MM_YYYY_AT.CSV (written to .tmp, then renamed).
 */
#include"uart.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dirent.h>
/* Data received from the controller */
extern char card_rx[11];
extern char time_stamp[6];
extern char rtc_date[11];
static char last_date[11]="";

/* Name of the day file */
const char *csv_name(void)
{
    static char name[40];
    snprintf(name,sizeof(name),"%s_AT.CSV",rtc_date);
    return name;
}

/* Use PC date if the received date is not valid */
static void check_rtc_date(void)
{
    int i,ok=1;
    time_t now=time(NULL);
    for(i=0;i<10;i++)
    {
        if(i==2 || i==5)
        {
            if(rtc_date[i]!='_')
            {
                ok=0;
                break;
            }
        }
        else if(rtc_date[i]<'0' || rtc_date[i]>'9')
        {
            ok=0;
            break;
        }
    }
    if(!ok)
    {
        strftime(rtc_date,sizeof(rtc_date),"%d_%m_%Y",localtime(&now));
    }
}

/* New day : reset state and total */
static void day_change_check(EMP *head)
{
    EMP *p;
    check_rtc_date();
    if(strcmp(rtc_date,last_date)==0)
        return;
    if(last_date[0]!='\0')
    {
        printf("day changed %s -> %s : new file %s\n",last_date,rtc_date,csv_name());
        for(p=head;p!=NULL;p=p->head)
        {
            p->states=0;
            strcpy(p->total_time,"00:00");
        }
    }
    strcpy(last_date,rtc_date);
}

/* Csv layout */
#define COLS 7
#define FIRST_SESSION 2
#define LAST_SESSION  (FIRST_SESSION+MAX_SESSIONS-1)
#define CSV_HEAD "CARD_ID,EMP_ID,IN-OUT(1),IN-OUT(2),IN-OUT(3),IN-OUT(4),TOTAL_DURATION\n"

/* Split a csv line into columns */
static void split_line(const char *line,char f[COLS][16])
{
    int c=0,i=0;
    const char *p;
    for(c=0;c<COLS;c++)
        f[c][0]='\0';
    c=0;
    for(p=line;*p!='\0' && *p!='\r' && *p!='\n';p++)
    {
        if(*p==',')
        {
            f[c][i]='\0';
            if(++c>=COLS)
                return;
            i=0;
        }
        else if(i<15)
        {
            f[c][i++]=*p;
        }
    }
    f[c][i]='\0';
}

/* Count sessions used today */
static int session_count(const char *card)
{
    FILE *in;
    char *line=NULL;
    char f[COLS][16];
    size_t cap=0;
    int c,count=0;

    in=fopen(csv_name(),"r");
    if(in==NULL)
        return 0;
    while(getline(&line,&cap,in)!=-1)
    {
        if(strncmp(line,card,8)==0 && line[8]==',')
        {
            split_line(line,f);
            for(c=FIRST_SESSION;c<=LAST_SESSION;c++)
            {
                if(f[c][0]!='\0')
                    count++;
            }
            break;
        }
    }
    free(line);
    fclose(in);
    return count;
}

/* Handle one employee scan */
void user_data(EMP *ptr,int fd)
{
    char *card=card_rx+1;
    static char last_card[9]="";
    static time_t last_time=0;
    time_t now=time(NULL);

    strtok(card,"$");
    day_change_check(ptr);

    if(strcmp(card,last_card)==0 && difftime(now,last_time)<DUP_SECONDS)
    {
        printf("duplicate scan ignored\n");
        serialPutchar(fd,'d');
        return;
    }
    strncpy(last_card,card,8);
    last_card[8]='\0';
    last_time=now;

    while(ptr!=NULL && strcmp(card,ptr->card_id)!=0)
    {
        ptr=ptr->head;
    }
    if(ptr==NULL)
    {
        printf("card not found\n");
        serialPutchar(fd,'n');
        return;
    }

    /* Inside -> OUT, otherwise -> IN */
    if(ptr->states)
    {
        ptr->states=0;
        strcpy(ptr->out_time,time_stamp);
        serialPutchar(fd,'o');
        printf("EMP NAME: %s\n",ptr->emp_name);
        printf("EMP ID: %s\n",ptr->emp_id);
        printf("OUT TIME: %s\n",ptr->out_time);
        total_time(ptr);
        printf("TOTAL WORKIN TIME: %s\n",ptr->total_time);
    }
    else
    {
        if(session_count(ptr->card_id)>=MAX_SESSIONS)
        {
            printf("max %d sessions reached\n",MAX_SESSIONS);
            serialPutchar(fd,'f');
            return;
        }
        ptr->states=1;
        strcpy(ptr->in_time,time_stamp);
        serialPutchar(fd,'i');
        printf("EMP NAME: %s\n",ptr->emp_name);
        printf("EMP ID: %s\n",ptr->emp_id);
        printf("IN TIME: %s\n",ptr->in_time);
        update_csv_time(ptr);
    }
}

/* Add this session to total time */
void total_time(EMP *ptr)
{
    int hr,min;
    int in_min,out_min,total_min,session;
    time_convert(&in_min,ptr->in_time);
    time_convert(&out_min,ptr->out_time);
    time_convert(&total_min,ptr->total_time);
    session=out_min-in_min;
    if(session<0)
        session+=24*60;
    total_min+=session;
    hr=(total_min/60)%100;
    min=total_min%60;
    ptr->total_time[0]=hr/10+'0';
    ptr->total_time[1]=hr%10+'0';
    ptr->total_time[2]=':';

    ptr->total_time[3]=min/10+'0';
    ptr->total_time[4]=min%10+'0';
    ptr->total_time[5]='\0';

    log_session(ptr,session);
    update_csv_time(ptr);
}
/* HH:MM to minutes */
void time_convert(int *ptr,char *str)
{
    int hr,min;
    hr=(str[0]-'0')*10+(str[1]-'0');
    min=(str[3]-'0')*10+(str[4]-'0');
    *ptr=hr*60+min;
}

/* Fill the first empty IN-OUT cell */
static void new_session(char f[COLS][16],EMP *ptr)
{
    int c;
    for(c=FIRST_SESSION;c<=LAST_SESSION;c++)
    {
        if(f[c][0]=='\0')
        {
            if(ptr->states==1)
                snprintf(f[c],16,"%s-",ptr->in_time);
            else
                snprintf(f[c],16,"%s-%s",ptr->in_time,ptr->out_time);
            return;
        }
    }
}
/* Open or close a session cell */
static void fill_line(char f[COLS][16],EMP *ptr)
{
    int c,last=-1;
    if(ptr->states==1)
    {
        new_session(f,ptr);
    }
    else
    {
        for(c=FIRST_SESSION;c<=LAST_SESSION;c++)
        {
            if(f[c][0]!='\0')
                last=c;
        }
        if(last>=0 && f[last][strlen(f[last])-1]=='-')
            snprintf(f[last]+strlen(f[last]),16-strlen(f[last]),"%s",ptr->out_time);
        else
            new_session(f,ptr);
    }
    snprintf(f[COLS-1],16,"%s",ptr->total_time);
}
/* Rewrite the day file with this employee's line updated */
void update_csv_time(EMP *ptr)
{
    FILE *in,*out;
    char *line=NULL;
    char file[40],tmp[48];
    char f[COLS][16];
    size_t cap=0;
    int found=0;

    strcpy(file,csv_name());
    snprintf(tmp,sizeof(tmp),"%s.tmp",file);
    out=fopen(tmp,"w");
    if(out==NULL)
    {
        printf("file not open \n");
        return;
    }

    in=fopen(file,"r");
    if(in==NULL)
    {
        fputs(CSV_HEAD,out);
    }
    else
    {
        while(getline(&line,&cap,in)!=-1)
        {
            line[strcspn(line,"\r\n")]='\0';
            if(strncmp(line,ptr->card_id,8)==0 && line[8]==',')
            {
                found=1;
                split_line(line,f);
                fill_line(f,ptr);
                fprintf(out,"%s,%s,%s,%s,%s,%s,%s\n",f[0],f[1],f[2],f[3],f[4],f[5],f[6]);
            }
            else
            {
                fprintf(out,"%s\n",line);
            }
        }
        fclose(in);
    }
    free(line);

    if(!found)
    {
        split_line("",f);
        snprintf(f[0],16,"%s",ptr->card_id);
        snprintf(f[1],16,"%s",ptr->emp_id);
        fill_line(f,ptr);
        fprintf(out,"%s,%s,%s,%s,%s,%s,%s\n",f[0],f[1],f[2],f[3],f[4],f[5],f[6]);
    }
    fclose(out);
    if(rename(tmp,file)!=0)
        printf("%s update failed\n",file);
}

/* Replace a card number with ******** in one file */
static void mask_file(const char *file,const char *card,int col)
{
    FILE *in,*out;
    char *line=NULL,*start;
    char tmp[64];
    size_t cap=0;
    int i;

    in=fopen(file,"r");
    if(in==NULL)
        return;
    snprintf(tmp,sizeof(tmp),"%s.tmp",file);
    out=fopen(tmp,"w");
    if(out==NULL)
    {
        fclose(in);
        return;
    }
    while(getline(&line,&cap,in)!=-1)
    {
        start=line;
        for(i=0;i<col && start!=NULL;i++)
        {
            start=strchr(start,',');
            if(start!=NULL)
                start++;
        }
        if(start!=NULL && strncmp(start,card,8)==0 &&
           (start[8]==',' || start[8]=='\n' || start[8]=='\r' || start[8]=='\0'))
        {
            memset(start,'*',8);
        }
        fputs(line,out);
    }
    free(line);
    fclose(in);
    fclose(out);
    if(rename(tmp,file)!=0)
        printf("%s update failed\n",file);
}

/* Mask a deleted card in all csv files */
void mask_card_csv(const char *card)
{
    DIR *dir=opendir(".");
    struct dirent *de;
    size_t n;
    if(dir!=NULL)
    {
        while((de=readdir(dir))!=NULL)
        {
            n=strlen(de->d_name);
            if(n>7 && strcmp(de->d_name+n-7,"_AT.CSV")==0)
                mask_file(de->d_name,card,0);
        }
        closedir(dir);
    }
    mask_file(LOG_FILE,card,1);
}
