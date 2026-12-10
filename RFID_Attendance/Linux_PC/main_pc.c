/*
 * FILE   : reader.c
 * PURPOSE: Main program of the PC
 *
 * WORKING FLOW:
 *   1. Open /dev/ttyUSB0 at 9600 baud.
 *   2. Load employee list from EMP_DATA_BASE and show it.
 *   3. Wait for a frame : 'A' = admin menu, 'U' = attendance.
 *   4. Save the database after each one.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "uart.h"

int main()
{
        int fd;
        EMP *ptr=NULL;
        char *card_id;
        /* Open serial port */
        if ((fd = serialOpen ("/dev/ttyUSB0",9600)) < 0)
        {

                fprintf (stderr, "Unable to open serial device: %s\n", strerror (errno)) ;
                return 1 ;
        }
        /* Load database */
        ptr=read_data();
        if(ptr==NULL)
        {
                printf("NULL \n");
        }
        show_users(ptr);
        printf("-------------------------\n");
        /* Serve cards one by one */
        while(1)
        {
            printf("waiting for card...\n");
                card_id=read_card(fd);
                if(card_id==NULL)
                {
                        fprintf(stderr,"serial read error\n");
                        break;
                }
                /* Admin card */
                if(*card_id=='A')
                {
        printf("-------------------------\n");
                        ptr=admin_menu(ptr,fd);
                        load_data(ptr);
        printf("-------------------------\n");
                }
                /* Employee card */
                else if(*card_id=='U')
                {
        printf("-------------------------\n");
                        user_data(ptr,fd);
                        load_data(ptr);
        printf("-------------------------\n");
                }
        }
        load_data(ptr);
        /* Close the port before exit */
        serialClose(fd);
        return 0;
}
