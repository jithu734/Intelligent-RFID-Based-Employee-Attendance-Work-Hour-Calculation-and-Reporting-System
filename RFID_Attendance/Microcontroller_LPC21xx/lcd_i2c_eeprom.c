/*
 * FILE   : i2c_lcd_eeprom.c
 * PURPOSE: I2C, LCD and EEPROM drivers
 *
 * WORKING FLOW:
 *   1. I2C functions : start, write, read, stop.
 *   2. LCD works in 4-bit parallel mode (names keep the I2C_ prefix).
 *   3. EEPROM (I2C) stores the admin cards, 8 bytes each.
 */
#include"defines.h"
#include"project.h"

/* Rough millisecond delay */
void delay(int ms)
{
        for(ms*=12000;ms>=0;ms--);
}
/* ---- I2C ---- */
void I2INIT()
{
        PINSEL0|=I2C;
        I2SCLL=DIV/2;
        I2SCLH=DIV/2;
        I2CONSET=1<<I2C_ENB;
}

void I2STA()
{
        I2CONSET=1<<STA;
        I2CONCLR=1<<SI;
        while(!((I2CONSET>>SI)&1));
        I2CONCLR=1<<STA;
}

void I2WRITE(char DATA)
{
        I2DAT=DATA;
        I2CONCLR=1<<SI;
        while(!((I2CONSET>>SI)&1));
}

void I2STO()
{
        I2CONSET=1<<STO;
        I2CONCLR=1<<SI;
        while(I2CONSET&(1<<STO));
}

char NACK()
{
        I2CONCLR=1<<AA;
        I2CONCLR=1<<SI;
        while(!((I2CONSET>>SI)&1));
        return I2DAT;
}

char MACK()
{
        I2CONSET=1<<AA;
        I2CONCLR=1<<SI;
        while(!((I2CONSET>>SI)&1));
        return I2DAT;
}

/* ---- LCD ---- */
static void lcd_delay_us(void)
{
        volatile int i;
        for(i=0;i<LCD_US_LOOP;i++);
}

/* Send 4 bits with one EN pulse */
static void lcd_write_nibble(char nibble)
{
        IOCLR0=LCD_DATA_MASK;
        IOSET0=((nibble&0x0F)<<LCD_D4);
        IOSET0=1<<LCD_EN;
        lcd_delay_us();
        IOCLR0=1<<LCD_EN;
        lcd_delay_us();
}

/* Send a command to LCD */
void I2C_LCD_CMD(char CMD,char SADD)
{
        IOCLR0=1<<LCD_RS;
        lcd_write_nibble((CMD>>4)&0x0F);
        lcd_write_nibble(CMD&0x0F);
        if(CMD==CLEAR || CMD==RTH)
                delay(2);
}

/* Send one character to LCD */
void I2C_LCD_DATA(char DATA,char SADD)
{
        IOSET0=1<<LCD_RS;
        lcd_write_nibble((DATA>>4)&0x0F);
        lcd_write_nibble(DATA&0x0F);
}

/* LCD power-up and 4-bit setup */
void I2C_LCD_INIT(char SADD)
{
        I2INIT();
        IODIR0|=LCD_PINS_MASK;
        IOCLR0=LCD_PINS_MASK;
        delay(20);
        IOCLR0=1<<LCD_RS;
        lcd_write_nibble(0x03);
        delay(5);
        lcd_write_nibble(0x03);
        delay(1);
        lcd_write_nibble(0x03);
        delay(1);
        lcd_write_nibble(0x02);
        delay(1);
        I2C_LCD_CMD(_4BIT_MODE_2L,SADD);
        I2C_LCD_CMD(DISP_ON,SADD);
        I2C_LCD_CMD(CLEAR,SADD);
        I2C_LCD_CMD(INC_DISP,SADD);
}
/* Print a string, skipping STX/ETX */
void I2C_LCD_STR(char *ptr,char SADD)
{
        while(*ptr)
        {
                if(*ptr>3)
                        I2C_LCD_DATA(*ptr++,SADD);
                else
                        ptr++;
        }
}
/* ---- EEPROM ---- */
/* Write 8 bytes */
void  eeprom_write(char *ptr,char ADD,int location)
{
        int i;
        I2STA();
        I2WRITE(ADD<<1);
        I2WRITE(0X00);
        I2WRITE(0X00+location);
        for(i=0;i<CARD_LEN;i++)
        {
                I2WRITE(*ptr++);
        }
        I2STO();
        delay(5);
}

/* Read 8 bytes */
void eeprom_read(char *PTR,char ADD,int location)
{
        int I=0;
        I2STA();
        I2WRITE(ADD<<1);
        I2WRITE(0X00);
        I2WRITE(0X00+location);
        I2STA();
        I2WRITE(ADD<<1|0X1);
        for(I=0;I<(CARD_LEN-1);I++)
        {
                PTR[I]=MACK();
        }
        PTR[I]=NACK();
        I2STO();
}
