#include"header.h"

void uart0_init(unsigned int baud)
{
	unsigned int pclk,result;
	
	if(VPBDIV==0X00)              //set pclk value base on VPBDIV
		pclk=15000000;
	else if(VPBDIV==0X01)
			pclk=60000000;
	else if(VPBDIV==0X02)
		pclk=30000000;
	
	result=pclk/(16*baud);       //calculate baud rate
	
	PINSEL0 |=0X05;            //Configure Tx(p0.0) & Rx(p0.1)
	U0LCR=0X083;                 //Unlock baud rate settings
	U0DLL=result & 0xFF;       //Extract lower byte using U0DLL
	U0DLM=(result>>8) & 0xFF;   //Extract Higher byte using U0DLM
	U0LCR=0X03;                 //Lock baud rate settings
}

#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned char data)
{
	U0THR=data;
	while(THRE==0);
}

#define RDR ((U0LSR>>0)&1)
unsigned char uart0_rx(void)
{
	while(RDR==0);
	return U0RBR;
}

void uart0_tx_string(char *str)
{
	while(*str)
	{
		uart0_tx(*str);
		str++;
	}
}

void uart0_rx_string(char *str,int ele)
{
	int i;
	for(i=0;i<ele;i++)
	{
		str[i]=uart0_rx();
		if(str[i]=='\r')
			break;
	}
	str[i]='\0';
}

void uart0_integer(int num)
{
	char a[10];
	int i=0;
	
	if(num==0)
		uart0_tx('0');
	if(num<0)
	{
		uart0_tx('-');
		num=-num;
	}
	
	while(num)
	{
		a[i]=(num%10)+48;
		num/=10;
		i++;
	}
	
	for(i=i-1;i>=0;i--)
		uart0_tx(a[i]);
}

void uart0_float(float num)
{
	//char a[10];
	int inum,i=0,k;
	float fnum;
	
	inum=num;
	uart0_integer(inum);
/*
	if (inum==0)
		uart0_tx('0');
	if(inum<0)
	{
		uart0_tx('-');
		inum=-inum;
	}
	
	while(inum)
	{
		a[i]=(inum%10)+48;
		inum/=10;
		i++;
	}
	
	for(i=i-1;i>=0;i--)
		uart0_tx(a[i]);
*/		
	inum=num;
	fnum=num-inum;
	uart0_tx('.');
	for(i=0;i<2;i++)           //only two decimal pint (0.00)
	{
		fnum*=10;
		k=fnum;
		uart0_tx(k+48);
		fnum=fnum-k;
	}
}
