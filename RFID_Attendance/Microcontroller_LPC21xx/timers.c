/*
 * FILE   : timers.c
 * PURPOSE: Timer0 delay and Timer1 menu timer
 *
 * WORKING FLOW:
 *   1. timer_init() resets both timers.
 *   2. delay0() waits (blocking).
 *   3. delay1() starts Timer1 and returns; menus check T1TC != T1MR0.
 */
#include"defines.h"
#include"project.h"
/* Reset timers, stop on match */
void timer_init()
{
        T0TCR=1<<1;
        T1TCR=1<<1;
        T0MCR=1<<2;
        T1MCR=1<<2;
}
/* Blocking delay in ms */
void delay0(int ms)
{
        if(ms<=0)
                return;
        T0TCR=1<<1;
        T0PR=TIMER_PR_1MS;
        T0MR0=ms;
                T0TC=0;
        T0TCR=1<<0;
        while(T0TC != T0MR0);
}
/* Non-blocking timer in ms */
void delay1(int ms)
{
        T1TCR=1<<1;
        T1MR0=ms;
        T1PR=TIMER_PR_1MS;
        T1TCR=1<<0;
                T0TC=0;
}
