/*
 * FILE   : keypad.c
 * PURPOSE: 4x4 keypad driver
 *
 * WORKING FLOW:
 *   1. All rows are low, so any pressed key pulls a column low.
 *   2. find_col() and find_row() locate the key.
 *   3. keypad() returns the character, or 0 if no key.
 */
#include"defines.h"
#include"project.h"
/* Key layout */
char key[4][4] ={"123*","456-","789+","c0=/"};
/* Rows as output, all low */
void KEYPAD_INIT()
{
        IODIR1=0xf<<ROW;
        IOCLR1=0xf<<ROW;
}
/* Level of column i */
int bitstat(int i)
{
        if((IOPIN1>>(COL+i))&1)
                return  1;
        return 0;
}
/* Which column is low */
int find_col()
{
        int i=0;
        for(i=0;i<=3;i++)
        {
                if(!bitstat(i))
                {
                        return i;
                }
        }
        return 0;
}
/* Make one row low at a time */
int find_row()
{
        int i=0;
        for(i=0;i<=3;i++)
        {
                IOCLR1=0xf<<ROW;
                IOSET1=(0xf&~(0x1<<i))<<ROW;
                if(COL_S!=NIBBLE)
                {
                        IOCLR1=0xf<<ROW;
                        return i;
                }
        }
        IOCLR1=0xf<<ROW;
        return 0;
}
/* Read one key (waits for release) */
char keypad()
{
        int col=0,row=0;
        if(COL_S!=NIBBLE)
        {
                col=find_col();
                row=find_row();
                delay(100);
                while(COL_S!=NIBBLE);
                return key[row][col];
        }
        return 0;
}
