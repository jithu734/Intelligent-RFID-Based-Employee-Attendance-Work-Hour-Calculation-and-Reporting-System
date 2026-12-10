/*
 * FILE   : RFID_ATS.c
 * PURPOSE: Main program of the controller
 *
 * WORKING FLOW:
 *   1. drivers_init() starts LCD, keypad, RTC, timers, interrupts and UARTs.
 *   2. Show project name, then loop showing RTC time and date.
 *   3. Menu switch pressed (flag=1) -> keypad menu.
 *   4. Card read -> check EEPROM admin cards.
 *   5. Admin card : send 'A' to PC, on 'r' enter admin_mode().
 *   6. User card  : send 'U' + time to PC, show the PC reply on LCD.
 */
#include"defines.h"
#include"project.h"
/* Set by the menu switch interrupt */
volatile int flag=0;
extern char time[16];
int main()
{
        char reply;
        /* Start all peripherals */
        drivers_init();
        /* Welcome screen */
        display("ATTENDIFY-RFID",LINE1);
        display("RFID ATTENDANCE",LINE2);
        delay0(2000);
        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);

        while(1)
        {
                /* Idle screen : time and date */
                read_time();
                display_time();
                /* Menu switch was pressed */
                if(flag==1)
                {
                        menu(&flag);
                }
                /* A card frame has arrived */
                if(READ_RFID())
                {
                                                __disable_irq();
                        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);

                        /* ADMIN card */
                        if(card_check())
                        {
                                display("Admin card",LINE1);
                                uart0_flush();
                                send_pc('A');
                                if(uart0_rx()=='r')
                                {
                                        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                        admin_mode();
                                }
                                else
                                {
                                        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                        display("pc not connected",LINE1);
                                        delay0(1000);
                                }
                                                                __enable_irq();
                        }
                        else
                        /* USER card */
                        {  __disable_irq();
                             display("EMP CARD",LINE1);

                                uart0_flush();
                                /* Send card number and time to PC */
                                send_pc('U');
                                time_stamp();
                             delay0(500);
                                /* PC received the frame, now wait for the result */
                                if(uart0_rx()=='r')
                                {
                                        reply=uart0_rx();
                                        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                        switch(reply)
                                        {
                                                case 'i':
                                                        display("IN RECORDE",LINE1);
                                                        read_time();
                                                        display(time,LINE2);
                                                        break;
                                                case 'o':
                                                        display("OUT RECORDE",LINE1);
                                                        read_time();
                                                        display(time,LINE2);
                                                        break;
                                                case 'n':
                                                        display("EMP NOT FOUND",LINE1);
                                                        break;
                                                case 'd':
                                                        display("DUPLICATE SCAN",LINE1);
                                                        break;
                                                case 'f':
                                                        display("MAX 4 IN-OUT",LINE1);
                                                        display("LIMIT REACHED",LINE2);
                                                        break;
                                                default:
                                                        display("PC ERROR",LINE1);
                                                        break;
                                        }
                                        delay0(1000);
                                }
                                else
                                {
                                        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                        display("pc not connected",LINE1);
                                        delay0(1000);
                                }
                        }
                        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                        /* Ignore frames received while processing */
                        RFID_FLUSH();
                }
                                __enable_irq();
        }
}
/* Initialise all drivers */
void drivers_init()
{
        I2C_LCD_INIT(I2C_LCD_ADD);
        KEYPAD_INIT();
        RTC_INIT();
        timer_init();
        INT0_CONF();
        UART1_INIT();
        UART1_INT();
}
