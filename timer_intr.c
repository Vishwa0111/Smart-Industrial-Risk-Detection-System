#include<lpc21xx.h>
#include"headerp.h"

extern int f1,f2,f3,f4,c=0;

void Timer0_handler(void)__irq
{
        c++;
        if(c%4==0)                      //vibration
                f4=1;
        else if(c%3==0)         //flame
                f3=1;
        else if(c%2==0)     //gas
                f2=1;
        else if(c%1==0)   //temp
                f1=1;
        T1IR=1;
        VICVectAddr=0;
}

void init_Timer1_intr(void)
{
        T1PC=0;
        T1PR=14999999;
        T1MR0=1;
        T1MCR=3;
        VICIntSelect=0;
        VICVectCntl5=5|(1<<5);
        VICVectAddr5=(unsigned int)Timer0_handler;
        VICIntEnable=1<<5;
        T1TCR=1;
}
                          
