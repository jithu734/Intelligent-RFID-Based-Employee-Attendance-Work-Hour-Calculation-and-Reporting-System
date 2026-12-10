/*
 * FILE   : uart1_1.c
 * PURPOSE: UART1 RFID reader, UART setup and card functions
 *
 * WORKING FLOW:
 *   1. Reader sends 0x02 + 8 digits + 0x03 on UART1.
 *   2. UART1_ISR() collects the bytes into rx_buf.
 *   3. READ_RFID() copies a complete frame to card_id.
 *   4. card_check() compares it with the admin cards in EEPROM.
 *   5. send_pc() sends type + 8 digits + $ to the PC.
 */
#include"defines.h"
#include"project.h"
/* Receive counter and buffers */
volatile int count=0;
char rx_buf[RFID_FRAME_LEN+1];
char card_id[RFID_FRAME_LEN+1];
extern int location[5];

/* Receive interrupt */
void UART1_ISR()__irq
{
        char ch;
        int lsr,bad,guard=0;
        while(!(U1IIR&0x01) && guard<32)
        {
                guard++;
                bad=0;
                /* Reading U1LSR clears error interrupts */
                lsr=U1LSR;
                if(lsr&0x1E)
                        bad=1;
                /* Read all bytes in the FIFO */
                while(U1LSR&1)
                {
                        ch=U1RBR;
                        if(count<RFID_FRAME_LEN)
                        {
                                /* Wait for the start byte */
                                if(count==0 && ch!=STX)
                                {
                                }
                                else
                                {
                                        rx_buf[count++]=ch;
                                        if(count==RFID_FRAME_LEN && rx_buf[RFID_FRAME_LEN-1]!=ETX)
                                                count=0;
                                }
                        }
                }
                /* Damaged frame : start again */
                if(bad && count<RFID_FRAME_LEN)
                        count=0;
        }
        /* End of interrupt */
        VICVectAddr=0;
}
/* Connect UART1 interrupt to VIC slot 1 */
void UART1_INT()
{
        VICIntSelect&=~(1<<select);
        VICVectAddr1=(int)UART1_ISR;
        VICVectCntl1=1<<5|select;
        VICIntEnable=1<<select;
}
/* Set UART1 (reader) and UART0 (PC) to 9600 baud */
void UART1_INIT()
{
        PINSEL0|=UART1;
        U1LCR=1<<DLAB |3<<WORDL;
        U1DLL=UARTDIV;
        U1DLM=0;
        U1LCR&=~(1<<DLAB);
        U1FCR=FIFO_ENABLE;
        U1IER=1<<0;

        PINSEL0|=UART0;
        U0LCR=1<<DLAB |3<<WORDL;
        U0DLL=UARTDIV;
        U0DLM=0;
        U0LCR&=~(1<<DLAB);
        U0FCR=FIFO_ENABLE;
}
/* Returns 1 when a full frame is ready */
int READ_RFID()
{
        int i;
        if(count==RFID_FRAME_LEN)
        {
                for(i=0;i<RFID_FRAME_LEN;i++)
                        card_id[i]=rx_buf[i];
                card_id[RFID_FRAME_LEN]='\0';
                count=0;
                I2C_LCD_CMD(CLEAR,I2C_LCD_ADD);
                display(card_id,LINE1);
                delay0(1000);
                return 1;
        }
        return 0;
}
/* Clear UART1 FIFO and frame counter */
void RFID_FLUSH()
{
        U1FCR=FIFO_ENABLE|(1<<1);
        count=0;
}
/* Returns 1 for an admin card (5 EEPROM slots) */
int card_check()
{
        char id[CARD_LEN];
        int i,j;
        for(i=0;i<5;i++)
        {
                eeprom_read(id,I2C_EEPROM_ADD,location[i]);
                for(j=0;j<CARD_LEN;j++)
                {
                        if(id[j]!=card_id[j+1] && id[j]>=32)
                        {
                                break;
                        }
                        if(j==(CARD_LEN-1))
                        {

                                return 1;
                        }
                }
        }

        return 0;
}
/* Frame to PC : ch + 8 digits + $ */
void send_pc(char ch)
{
        int i;
        uart0_tx(ch);
        for(i=0;i<CARD_LEN;i++)
        {
                uart0_tx(card_id[1+i]);
        }
        uart0_tx('$');
}
