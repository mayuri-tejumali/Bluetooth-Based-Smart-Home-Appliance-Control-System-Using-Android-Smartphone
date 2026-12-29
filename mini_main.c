#include"header.h"
#include<lpc21xx.h>
#define sw1 ((IOPIN0>>14)&1)
#define sw2 ((IOPIN0>>15)&1)
#define sw3 ((IOPIN0>>16)&1)
#define fan  (1<<17)
#define bulb (1<<19)
#define status_led (1<<18)
int main()
{
        unsigned int temp;
        int c1=0,c2=0,mode=0;
        lcd_init();
        uart0_init(9600);
        IODIR0=fan|bulb|status_led;
        IOSET0=fan|bulb|status_led;
//delay_ms(100);
        uart0_tx_string("\r\na.fan ON");
        uart0_tx_string("\r\nb.fan OFF");
        uart0_tx_string("\r\nc.bulb ON");
        uart0_tx_string("\r\nd.bulb OFF");
        while(1)
        {
                if(sw3==0)
                {
                        delay_ms(2);
                        if(sw3==0)
                        {
                                while(sw3==0);
                                mode=!mode;
                        }
                }
                if(mode==0)
                {
                        IOSET0=status_led;
                        if(U0LSR&1)
                        {
                                temp=uart0_rx();
                                uart0_tx(temp);
//while(uart0_rx()!=13);
 if(temp=='a')
                                {
                                        IOCLR0=bulb;
                                        lcd_string("bulb is on");
                                }
                                else if(temp=='b')
                                {
                                        IOSET0=bulb;
                                        lcd_string("bulb is off");

                                }
                                else if(temp=='c')
                                {
                                        IOCLR0=fan;
                                   lcd_string("fan is on");
                                }
                                else if(temp=='d')
                                {
                                        IOSET0=fan;
                                                lcd_string("fan is off");
                                }
                                else
                                {
                                        uart0_tx_string("\r\ninvalid option");
                                }
                        }
                }
                else if(mode==1)
                {
                        IOCLR0=status_led;
                        if(sw1==0)
                        {
                                delay_ms(2);
                                if(sw1==0)
                                {
                                        while(sw1==0);
                                        c1++;
                                        if(c1==1)
                                        {
                                                IOCLR0=bulb;
																								 }
                                        else
                                        {
                                                IOSET0=bulb;
                                                c1=0;
                                        }
                                }
                        }
                        if(sw2==0)
                        {
                                delay_ms(2);
                                if(sw2==0)
                                {
                                        while(sw2==0);
                                        c2++;
                                        if(c2==1)
                                        {
                                                IOCLR0=fan;
                                        }
                                        else
                                        {
                                                IOSET0=fan;
                                                c2=0;
                                        }
                                }
                        }
                }
        }
}
                                                                