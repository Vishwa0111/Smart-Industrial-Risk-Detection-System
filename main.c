#include <lpc21xx.h>
#include "headerp.h"

#define Flame     ((IOPIN0 >> 10) & 1)
#define Vibration ((IOPIN0 >> 11) & 1)
#define LED1  (1<<4) //temp
#define LED2  (1<<5) //gas
#define LED3  (1<<6) //flame
#define LED4  (1<<7) //vibration

int f1, f2, f3, f4;

int main()
{
    unsigned int adc_val;
    float temp = 0.0, sum = 0.0, avg = 0.0, vout;
    int i;

    unsigned int mq2_val;

    uart0_init(9600);
    adc_init();
    init_Timer1_intr();

    IODIR0 |= LED1 | LED2 | LED3 | LED4;
    IOSET0 = LED1 | LED2 | LED3 | LED4;

    uart0_tx_string("Smart Industrial Risk Detection System\r\n");

    while(1)
    {
        /* TEMPERATURE SENSOR */
        if(f1 == 1)
        {
            f1 = 0;

            sum = 0;
            for(i = 0; i < 30; i++)
            {
                adc_val = adc_read(1);
                vout = (adc_val * 3.3) / 1023;
                temp = vout * 100;
                sum = sum + temp;
            }

            avg = sum / 30;
            uart0_tx_string("Average Temp Value : ");
            uart0_float(avg);
            uart0_tx_string("\r\n");

            if(avg > 50)
            {
                uart0_tx_string("Alert! Temperature Exceeds\r\n");
                IOCLR0 = LED1;
            }
            else
            {
                uart0_tx_string("Temperature Normal\r\n");
                IOSET0 = LED1;
            }

            uart0_tx_string("\r\n");
        }

        /* MQ2 GAS SENSOR */
        if(f2 == 1)
        {
            f2 = 0;

            mq2_val = adc_read(2);

            uart0_tx_string("MQ2 Value : ");
            uart0_integer(mq2_val);
            uart0_tx_string("\r\n");

            if(mq2_val > 200)
            {
                uart0_tx_string("Smoke Detected\r\n");
                IOCLR0 = LED2;
            }
            else
            {
                uart0_tx_string("Smoke NOT Detected\r\n");
                IOSET0 = LED2;
            }

            uart0_tx_string("\r\n");
        }

        /* FLAME SENSOR */
        if(f3 == 1)
        {
            f3 = 0;

            if(Flame == 0)
            {
                uart0_tx_string("Flame Detected\r\n");
                IOCLR0 = LED4;
            }
            else
            {
                uart0_tx_string("Flame Not Detected\r\n");
                IOSET0 = LED4;
            }

            uart0_tx_string("\r\n");
        }

        /* VIBRATION SENSOR */
        if(f4 == 1)
        {
            f4 = 0;

            if(Vibration == 1)
            {
                uart0_tx_string("Vibration Detected\r\n");
                IOCLR0 = LED3;
            }
            else
            {
                uart0_tx_string("Vibration Not Detected\r\n");
                IOSET0 = LED3;
            }

            uart0_tx_string("\r\n");
        }
    }
}
