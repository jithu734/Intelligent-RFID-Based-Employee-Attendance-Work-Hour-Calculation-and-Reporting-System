/*
 * FILE   : uart0.c
 * PURPOSE: UART0 : communication with the Linux PC, and admin mode
 *
 * WORKING FLOW:
 *   1. uart0_tx() sends one byte, uart0_rx() waits for one byte (Timer0 limit).
 *   2. admin_mode() keeps the clock on the LCD and waits for a PC command.
 *   3. 'c' = scan a card and send it, 'a' 'd' 'e' = show result, 'q' = exit.
 */
#include"defines.h"
#include"project.h"
char dummy=0;
/* Send one byte to PC */
void uart0_tx(char ch)
{
        while(!((U0LSR>>5)&1));
        U0THR=ch;
}

/* Wait up to ms for one byte, returns 0 on timeout */
char uart0_rx_wait(int ms)
{
        char ch=0;
        T0TCR=1<<1;
        T0PR=TIMER_PR_1MS;
        T0MR0=ms;
        T0TCR=1<<0;
        while(T0TCR&1)
        {
                if(U0LSR&1)
                {
                        ch=U0RBR;
                        break;
                }
        }
        T0TCR=0;
        return ch;
}

/* Receive with the normal PC timeout */
char uart0_rx()
{
        return uart0_rx_wait(PC_TIMEOUT_MS);
}

/* Throw away old received bytes */
void uart0_flush()
{

        while(U0LSR&1)
                dummy=U0RBR;
}

/* Handle PC commands while the admin card session is active */
void admin_mode()
{
        char ch;
        int retry;
        while(1)
        {
                read_time();
                display_time();
                /* Wait 200 ms for a command so the clock keeps updating */
                ch=uart0_rx_wait(200);
                switch(ch)
                {
                        case 'a':I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                 display("card add suc",LINE1);
                                 delay0(2000);
                                 I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                 break;
                        case 'd':
                                 I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                 display("card delete",LINE1);
                                 delay0(2000);
                                 I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                 break;
                        case 'e':
                                 I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                 display("card edited",LINE1);
                                 delay0(1000);
                                 I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                 break;

                        case 'q':I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                 display("Admin exit",LINE1);
                                 delay0(1000);
                                 I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                 return;
                        /* PC asks for a card : scan and send, up to 3 tries */
                        case 'c':
                                                                 __enable_irq();
                                 retry=0;
                                 do
                                 {
                                        display("card scann..   ",LINE1);
                                        RFID_FLUSH();
                                        while(!READ_RFID());
                                        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                        uart0_flush();
                                        send_pc('C');
                                        retry++;
                                 }while(uart0_rx()!='r' && retry<3);
                                 RFID_FLUSH();
                                 I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                 /* No acknowledge from PC */
                                 if(retry>=3)
                                 {
                                        display("pc not connected",LINE1);
                                        delay0(1000);
                                        I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                                        return;
                                 }
                                                                  __disable_irq();
                                 break;
                        default:
                                 break;
                }
        }
}
