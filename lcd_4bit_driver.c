#include"header.h"

void lcd_init(void)
{
	IODIR1=0XFE0000;    //set all pin as o/p direction
	lcd_cmd(0x02);     //Enable 4bit driver mode
	lcd_cmd(0x28);     //Enable two rows in 4 bit mode
	lcd_cmd(0x0E);     //Enable cursor
	//lcd_cmd(0x0F);     //Blink Cursor
	lcd_cmd(0x01);     //Clear screen
}

void lcd_data(unsigned char data)
{
	unsigned int temp;
	
	/*Higher 4bit*/
	IOCLR1=0XFE0000;                //clear all pins of lcd
	temp=(data&0xF0)<<16;          //Extract higher 4bit data	
	IOSET1=temp;              
	
	IOSET1=1<<17;         //RS=1 
	IOCLR1=1<<18;         //RW=0
	IOSET1=1<<19;         //EN=1
	delay_ms(2);
	IOCLR1=1<<19;         //EN=0;
	
//Lower 4bit
	IOCLR1=0XFE0000;
	temp=(data&0x0F)<<20;
	IOSET1=temp;
	
	IOSET1=1<<17;       //RS=1   (Data mode)
	IOCLR1=1<<18;       //RW=0   (Writing mode)
	IOSET1=1<<19;       //EN=1
	delay_ms(2);
	IOCLR1=1<<19;       //EN=0
		
}

void lcd_cmd(unsigned char cmd)
{
	unsigned int temp;
//Higher 4bit	
	IOCLR1=0XFE0000;
	temp=(cmd&0xF0)<<16;
	IOSET1=temp;
	
	IOCLR1=1<<17;        //RS=0; (Command monde)
	IOCLR1=1<<18;        //RW=0;
	IOSET1=1<<19;        //EN=1;
	delay_ms(2);
	IOCLR1=1<<19;        //EN=0;

//Lower 4bit
	temp=(cmd&0x0F)<<20;
	IOSET1=temp;
	
	IOCLR1=1<<17;
	IOCLR1=1<<18;
	IOSET1=1<<19;
	delay_ms(2);
	IOCLR1=1<<19;
}

void lcd_string(char *str)
{
	while(*str)
	{
		lcd_data(*str);
		str++;
	}
}

void lcd_integer(int num)
{
	char a[10];
	int i=0;
	
	if(num==0)
		lcd_data('0');
	if(num<0)
	{	lcd_data('-');
		num=-num;
	}	
	
	while(num)
	{
		a[i]=(num%10)+48;
		num/=10;
		i++;
	}
	
	for(i=i-1;i>=0;i--)
		lcd_data(a[i]);

}

void lcd_float(float num)
{
	int inum,i=0,k;
	float fnum;
	
	inum=num;
	lcd_integer(inum);
	
	inum=num;
	fnum=num-inum;
	lcd_data('.');
	
	for(i=0;i<2;i++)           //only two decimal pint (0.00)
	{
		fnum*=10;
		k=fnum;
		lcd_data(k+48);
		fnum=fnum-k;
	}
}
