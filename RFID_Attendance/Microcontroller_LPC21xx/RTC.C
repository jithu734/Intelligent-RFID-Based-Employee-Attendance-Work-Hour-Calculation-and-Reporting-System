/*
 * FILE   : RTC.C
 * PURPOSE: Real time clock and LCD text helpers
 *
 * WORKING FLOW:
 *   1. RTC_INIT() starts the clock.
 *   2. read_time() fills the time and date strings.
 *   3. display_time() shows them on the LCD.
 *   4. time_stamp() sends HH:MM to the PC.
 */
#include"defines.h"
#include"project.h"
/* Text buffers */
char time[16]="00:00:00";
char date[16]="dd:mm:yyyy";

/* Start RTC */
void RTC_INIT()
{
        #ifndef _LPC2129_
        PREINT=preint;
        PREFRAC=prefrac;
        CCR=1<<0;
        #else
        CCR=1<<1;
        CCR=(1<<0)|(1<<4);
        #endif
}
/* Read RTC into the strings */
void  read_time()
{
        sec(time);
        min(time);
        hour(time);
        day(date);
        month(date);
        year(date);
}
/* Line 1 time, line 2 date */
void display_time()
{
        display(time,LINE1);
        display(date,LINE2);
}
/* Convert each RTC value to characters */
void sec(char *time)
{
        time[7]=((SEC%10)+'0');
        time[6]=((SEC/10)+'0');
}
void min(char *time)
{
        time[4]=((MIN%10)+'0');
        time[3]=((MIN/10)+'0');
}
void hour(char *time)
{
        time[1]=((HOUR%10)+'0');
        time[0]=((HOUR/10)+'0');
}
void day(char *date)
{
        date[1]=((DOM%10)+'0');
        date[0]=((DOM/10)+'0');
}
void month(char *date)
{
        date[4]=((MONTH%10)+'0');
        date[3]=((MONTH/10)+'0');
}
void year(char *date)
{
        int year=YEAR;
        date[9]=((year%10)+'0');
        year/=10;
        date[8]=((year%10)+'0');
        year/=10;
        date[7]=((year%10)+'0');
        year/=10;
        date[6]=(year+'0');
}
/* Print a string on the given LCD line */
void display(char *str,const char cmd)
{
        delay0(1);
        I2C_LCD_CMD(cmd,I2C_LCD_ADD);
        delay0(1);
        I2C_LCD_STR(str,I2C_LCD_ADD);
}

/* Send HH:MM to PC (5 bytes) */
void time_stamp()
{
        int i;
        read_time();
        for(i=0;i<5;i++)
        {
                uart0_tx(time[i]);
        }
}
