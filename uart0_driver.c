#include<lpc21xx.h>
void uart0_float(double f);
void uart0_integer(int num);
int temp;
void uart0_init(unsigned int baud)
{
unsigned int result,pclk;
if(VPBDIV==0x0)
pclk=15000000;
else if(VPBDIV==0x01)
pclk=60000000;
else if(VPBDIV==0x3)
	pclk=30000000;
result=pclk/(16*baud);
PINSEL0|=0x00000005;
U0LCR=0x83;
U0DLL=result&0xff;
U0DLM=(result>>8)&0xff;
U0LCR=0x03;
}

#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned char data)
{
U0THR=data;
while(THRE==0);
}
#define RDR (U0LSR&1)
unsigned char uart0_rx(void)
{
while(RDR==0);
	temp=U0RBR;
}

void uart0_tx_string(char * p)
{
while(*p)
{
uart0_tx(*p);
	p++;
}
}
void uart0_integer(int num)
{
char buf[10];
	sprintf(buf,"%d",num);
	uart0_tx_string(buf);
}
void uart0_float(double f)
{
char buf[10];
	sprintf(buf,"%.1f",f);
	uart0_tx_string(buf);
}


