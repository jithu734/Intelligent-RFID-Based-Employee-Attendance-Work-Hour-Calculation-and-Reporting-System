/*
 * FILE   : project.h
 * PURPOSE: Function prototypes of the controller
 *
 * WORKING FLOW:
 *   1. Included after defines.h.
 *   2. Lets one .c file call functions written in another .c file.
 */
/* LCD, I2C and EEPROM */
void I2C_LCD_INIT(char);
void I2C_LCD_CMD(char ,char);
void I2C_LCD_DATA(char ,char);
void I2INIT(void);
void I2STA(void);
void I2STO(void);
void I2WRITE(char data);
char NACK(void);
char MACK(void);
void I2C_LCD_STR(char *,char);
void delay(int);
void eeprom_write(char *,char,int );
void eeprom_read(char *,char,int );

/* RFID reader (UART1) */
void UART1_INT(void);
void UART1_ISR(void)__irq;
void UART1_INIT(void);
int READ_RFID(void);
void RFID_FLUSH(void);
/* Keypad */
void KEYPAD_INIT(void);
int bitstat(int );
int find_col(void);
int find_row(void);
char keypad(void);
 /* RTC and LCD display */
 void RTC_INIT(void);
 void  read_time(void);
 void display_time(void);
 void sec(char *);
 void min(char *);
 void hour(char *);
 void day(char *);
 void month(char *);
 void year(char *);
 void display(char *,const char );

 /* Timers */
 void timer_init(void);
 void delay0(int);
 void delay1(int);
 /* Menu switch interrupt */
 void INT0_CONF(void);
 void INT_BUTTEN(void)__irq;

void drivers_init(void);

/* Keypad menu */
void read_card(void);
void edit_rtc (void);

void back_space(void);
char  scan_card_no(void);
void card_saving(char ,char *);
void menu( volatile int *);
int TIME(char *,int ,int );
/* Admin card check and PC communication (UART0) */
int card_check(void);
void send_pc(char );
void uart0_tx(char );
char uart0_rx(void);
char uart0_rx_wait(int );
void uart0_flush(void);
void admin_mode(void);
 void time_stamp(void);
