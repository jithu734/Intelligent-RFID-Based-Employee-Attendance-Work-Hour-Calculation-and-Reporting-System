/*
 * FILE   : EXT_INT.c
 * PURPOSE: Menu switch interrupt (EINT0 on P0.16)
 *
 * WORKING FLOW:
 *   1. INT0_CONF() sets the pin, edge mode and VIC slot 0.
 *   2. Switch press runs INT_BUTTEN(), which sets flag=1.
 *   3. Main loop sees the flag and opens the menu.
 */
#include"defines.h"
#include"project.h"
extern volatile int flag;
/* Configure EINT0 */
void INT0_CONF()
{
        PINSEL1|=1<<0;
        VICIntSelect&=~(1<<ENT0_CHAN);
        VICVectAddr0=(int)INT_BUTTEN;
        VICVectCntl0=1<<5|ENT0_CHAN;
        EXTMODE|=1<<EINT0_BIT;
        EXTINT=1<<EINT0_BIT;
        VICIntEnable=1<<ENT0_CHAN;
}

/* ISR : set flag and clear the interrupt */
void INT_BUTTEN()__irq
{
        flag=1;
        EXTINT=1<<EINT0_BIT;
        VICVectAddr=0;
}
