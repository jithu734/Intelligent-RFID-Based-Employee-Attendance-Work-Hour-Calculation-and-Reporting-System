/*
 * FILE   : uart.h
 * PURPOSE: Common header of the PC program
 *
 * WORKING FLOW:
 *   1. Defines file name and limits.
 *   2. EMP structure = one employee (linked list node).
 *   3. Prototypes shared by all PC files.
 */
#ifndef _UART_H_
#define _UART_H_
/* Settings */
#define LOG_FILE "attendance_log.csv"
#define MAX_SESSIONS 4
#define DUP_SECONDS 5
/* Employee record ("head" points to the next node) */
typedef struct emplooy
{
    char emp_name[20];
        char card_id[9];
        char emp_id[10];
        char in_time[6];
        char out_time[6];
        char total_time[6];
        int states;
        struct emplooy *head;
}EMP;

/* Serial port */
int   serialOpen      (const char *device, const int baud) ;
void  serialClose     (const int fd) ;
void  serialFlush     (const int fd) ;
void  serialPutchar   (const int fd, const unsigned char c) ;
int   serialGetchar   (const int fd) ;
/* Admin, attendance, database and report functions */
EMP*  admin_menu      (EMP *,int);
char* read_card       (int);
EMP*  Add_card        (char *,EMP  *);
EMP*  delete_card     (char *,EMP *);
void  edit_card       (char *,EMP  *);
void  user_data       (EMP *,int );
EMP * read_data       (void);
void  load_data       (EMP *);
void  show_users      (EMP *);
void  update_csv_time (EMP *);
void  time_convert    (int *,char *);
void  total_time      (EMP *);
const char *csv_name  (void);
void  mask_card_csv   (const char *);
void  log_session     (EMP *,int);
void  report_menu     (void);
#endif
