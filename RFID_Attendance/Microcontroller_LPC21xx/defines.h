/*
 * FILE   : defines.h
 * PURPOSE: All constants and pin numbers of the controller
 *
 * WORKING FLOW:
 *   1. Included by every .c file of the controller.
 *   2. Gives LCD, I2C, UART, keypad, RTC, interrupt and RFID values.
 */
#ifndef _DEFINES_H_
#define _DEFINES_H_
#include<lpc21xx.h>
/* Peripheral clock */
#define PCLK 15000000

/* I2C pins, device addresses and LCD commands */
#define I2C 0x00000050
#define I2C_LCD_ADD 0X27
#define I2C_EEPROM_ADD 0x50
#define CLEAR 0x1
#define RTH 0x2
#define INC_DISP 0x06
#define DISP_ON 0x0c
#define SHIF_CUR_L 0X10
#define _4BIT_MODE_2L 0x28

#define LINE1 0x80
#define LINE2 0xc0

/* I2C control register bits and speed */
#define STA 5
#define STO 4
#define SI 3
#define AA 2
#define I2C_ENB 6
#define I2C_SPEED 100000
#define DIV (PCLK/I2C_SPEED)


/* LCD 16x2, 4-bit mode (RW to GND) */
#define LCD_D4 12
#define LCD_DATA_MASK (0xF<<LCD_D4)
#define LCD_RS 17
#define LCD_EN 18
#define LCD_PINS_MASK (LCD_DATA_MASK|(1<<LCD_RS)|(1<<LCD_EN))
#define LCD_US_LOOP 600

/* UART settings */
#define BAUD 9600
#define UARTDIV (PCLK/(16*BAUD))
#define UART0 0x00000005
#define UART1 0x00050000
#define DLAB 7
#define WORDL 0
#define select 7
#define FIFO_ENABLE 0x01
/* Keypad pins (port 1) */
#define ROW 16
#define COL 20
#define COL_S ((IOPIN1>>COL)&0xf)
#define NIBBLE 0xf

/* RTC prescaler values */
#define preint  ((int)(PCLK/32768)-1)
#define prefrac   (PCLK-(preint+1)*32768)
/* Menu switch interrupt (EINT0) */
#define ENT0_CHAN 14
#define EINT0_BIT 0

/* RFID frame : 0x02 + 8 digits + 0x03 */
#define RFID_FRAME_LEN 10
#define CARD_LEN 8
#define STX 0x02
#define ETX 0x03

/* Reply time limit from PC and 1 ms timer prescaler */
#define PC_TIMEOUT_MS 3000
#define TIMER_PR_1MS ((PCLK/1000)-1)

#endif
