/*
 * FILE   : menu.c
 * PURPOSE: Keypad menu : admin card change and RTC setting
 *
 * WORKING FLOW:
 *   1. menu() opens on switch press and runs until Timer1 expires.
 *   2. Option 1 : read_card() - enter or scan an admin card, save to slot 0-4.
 *   3. Option 2 : edit_rtc() - set time and date.
 *   4. Key 'c' exits, '=' is backspace, '/' is enter.
 */
#include"defines.h"
#include"project.h"
/* EEPROM address of the 5 admin card slots */
int location[5]={0,10,20,40,50};
extern char card_id[10];
char ID_BUFFER[8];
/* Main menu */
void menu(volatile int *flag)
{
        char k_value=0;
       I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
           I2C_LCD_CMD(LINE1,I2C_LCD_ADD);
                                delay1(1000*15);
        while(T1TC!=T1MR0)
        {

                                display("1.ADMIN CHANGE",LINE1);

                                display("2.RTC INFO CHANGE",LINE2);
                k_value=keypad();
                switch(k_value)
                {
                        case '1':
                                 read_card();
                                I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                 delay1(1000*5);
                                 break;

                        case '2':
                                 edit_rtc();
                                                                 I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                                                 delay1(1000*5);
                                 break;
                        case 'c':T1TC=T1MR0;
                                                                 break;
                }
        }
                *flag=0;
                I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);

}

/* Add an admin card */
void read_card()
{

        int k_value,id_lenth=0,card_no;

        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
        while(T1TC!=T1MR0)
        {
                        display("1.ENTER ID     ",LINE1);
                        display("2.SCAN ID      ",LINE2);
                        k_value=keypad();
                        switch(k_value)
                        {
                                /* Type the card number */
                                case '1':
                                                card_no=scan_card_no();
                                                if(card_no=='c')
                                                {
                                                   break;
                                                 }
                                                I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                                display("1.Enter ID (0-9)",LINE1);
                                                I2C_LCD_CMD(LINE2,I2C_LCD_ADD);
                                                while(id_lenth<8)
                                                {
                                                        while(((k_value=keypad())==0));
                                                        if(k_value>='0' && k_value<='9')
                                                        {
                                                                ID_BUFFER[id_lenth++]=k_value;
                                                                I2C_LCD_DATA(k_value,I2C_LCD_ADD);
                                                        }
                                                        else if(k_value=='=')
                                                        {
                                                                back_space();
                                                                --id_lenth;
                                                        }
                                                        else if(k_value=='c')
                                                        {
                                                                I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                                                I2C_LCD_STR(" CARD IS CANCELED",LINE1);
                                                                I2C_LCD_STR("RE-ENTER TO ADD",LINE2);
                                                                delay0(500);
                                                                id_lenth=0;
                                                                break;
                                                        }

                                                }
                                                if(id_lenth!=0)
                                                {

                                                        card_saving(card_no,ID_BUFFER);
                                                }
                                                T1TC=T1MR0;
                                            break;

                                /* Scan the card */
                                case '2':
                                                card_no=scan_card_no();
                                                if(card_no=='c')
                                                        break;
                                                I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                                 display("CARD SCAN....",LINE1);
                                                 while(READ_RFID()==0);
                                                 display(card_id,LINE2);
                                                                                                 delay0(500);

                                                 card_saving(card_no,card_id+1);
                                                 break;

                                case 'c':T1TC=T1MR0;
                                                                break;
                  }
                }
}
/* Change RTC values */
void edit_rtc()
{
        int k_value;
        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                delay1(5000);
        while(T1TC!=T1MR0)
        {
                display("1.min 2.hr 3.dd",LINE1);
                display("4.MM 5.yy 6.DOW",LINE2);
                k_value=keypad();
                        switch(k_value)
                        {
                                case '1':
                                                        MIN=TIME("MIN (0-60)",0,60);
                                                break;
                                case '2':
                                                        HOUR=TIME("HH (0-23)",0,24);
                                                break;
                                case '3':
                                                        DOM=TIME("DATE (0-31)",0,32);
                                                break;
                                case '4':
                                                          MONTH=TIME("MM (0-12)",0,13);
                                                break;
                                case '5':
                                                        YEAR=TIME("YY (0-2026)",0,2027);
                                                break;
                                                                case '6':
                                                DOW=TIME("DOW (0-6)",0,7);

                                                break;
                                case 'c':T1TC=T1MR0;
                                                break;
                        }

        }

}
/* Read a number below max from keypad */
int TIME(char *str,int min,int max)
{
        int value=0,k_value;
        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
        display(str,LINE1);
        I2C_LCD_CMD(LINE2,I2C_LCD_ADD);
        delay1(5000);
        while((k_value=keypad())!='/')
        {
                if(k_value>='0' && k_value<='9')
                {
                        value=(value*10)+(k_value-'0');

                        I2C_LCD_DATA(k_value,I2C_LCD_ADD);
                }
                if(value>=max)
                {
                        value=0;
                        display("WRONG INPUT     ",LINE1);
                        display("TRY AGAIN       ",LINE2);
                        delay0(500);
                        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                display(str,LINE1);
                        I2C_LCD_CMD(LINE2,I2C_LCD_ADD);
                        T1TC=0;
                }
                if(k_value=='=')
                {
                        value/=10;
                        back_space();
                }
        }

  return value;
}

/* Erase last character on LCD */
void back_space()
{
        I2C_LCD_CMD(SHIF_CUR_L,I2C_LCD_ADD);
        I2C_LCD_DATA(' ',I2C_LCD_ADD);
        I2C_LCD_CMD(SHIF_CUR_L,I2C_LCD_ADD);
}
 /* Ask for slot number 0-4 */
 char  scan_card_no()
 {
        char k_value;
        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
        display("1.CARD NO(0-4)",LINE1);
        I2C_LCD_CMD(LINE2,I2C_LCD_ADD);
        while(!((((k_value=keypad())>='0') && (k_value<='4') )||k_value=='c'))
         {              if(k_value!=0)
                                {
                I2C_LCD_DATA(k_value,I2C_LCD_ADD);
                delay0(500);
                display("WRN CARD NO(0-4)",LINE1);
                delay0(100);
                display("1.CARD NO(0-4)  ",LINE1);
                I2C_LCD_CMD(LINE2,I2C_LCD_ADD);
                                }
         }
         I2C_LCD_DATA(k_value,I2C_LCD_ADD);
         delay0(100);
         return k_value;
 }
 /* Save card number into the chosen slot */
 void card_saving(char card_no,char *buffer)
 {
                        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                        I2C_LCD_STR("card saved with",LINE1);
                        I2C_LCD_CMD(LINE2,I2C_LCD_ADD);
                        I2C_LCD_DATA(card_no,I2C_LCD_ADD);
                        eeprom_write(buffer,I2C_EEPROM_ADD,location[card_no-'0']);
                                                delay0(500);
 }
