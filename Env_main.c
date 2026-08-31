//Environmental Monitoring//
#include"header.h"
#include<stdio.h>

#define LED1 (1<<17)
#define LED2 (1<<18)
#define LED3 (1<<19)
#define rain ((IOPIN0>>5)&1)    //Rain water sensor

int main()
{	
	unsigned int adc_val1, adc_val2, adc_val3,i;
	float temp,vout,mois,light;
	char data[20],b[20];
	IODIR0=LED1|LED2|LED3;
	uart0_init(9600);
	lcd_init();
	adc_init();
	
	while(1)
	{
		uart0_tx_string("-----Environmental Monitoring System-----\r\n");
		
		adc_val1=adc_read(0);							//Temperature sensor (p0.27)
		vout=(adc_val1*3.3)/1023;
		temp=(vout*100.0)/3.3;	   				

		adc_val2=adc_read(1);							//LDR sensor (p0.28)
		light=(adc_val2*100.0)/1024;		

		adc_val3=adc_read(2);	 						//Soil moisture sensor	(p0.29)
		mois=(adc_val3*100.0)/1024;

		/*Temparature */
		sprintf(data,"Temp: %.2f C",temp);
		uart0_tx_string(data);
		uart0_tx_string("\r\n");
		lcd_cmd(0x01);
		lcd_cmd(0x80);         	
		lcd_string(data);	

		/*Light Level */
		uart0_tx_string("Light Level: ");
		
		if(light<=15)
			uart0_tx_string("High\r\n");
		else if(light<=30)
			uart0_tx_string("Normal\r\n");
		else if(light<=60)
			uart0_tx_string("Medium\r\n");
		else
			uart0_tx_string("Low\r\n");
	
		/*Soil Moisture */
		sprintf(b,"Soil moisture: %.2f %%",100-mois);
		uart0_tx_string(b);
	
		uart0_tx_string("\r\nSoil Status: ");
		if(mois >= 80)
			uart0_tx_string("Very Dry");
		else if(mois >= 65)
			uart0_tx_string("Dry");
		else if(mois >= 45)
			uart0_tx_string("Moderate");
		else if(mois >= 25)
			uart0_tx_string("Wet");
		else
			uart0_tx_string("Very Wet");
		
		/*Rain water*/
		uart0_tx_string("\r\nRain: "); 
		if(rain==0)
			uart0_tx_string("Detected\r\n");
		else
			uart0_tx_string("No Rain\r\n");
			
		/*System Status*/
		uart0_tx_string("System status: ");
		lcd_cmd(0xc0);
		lcd_string("Status: ");
		
		if(temp>45)
		{	uart0_tx_string("HOT\r\n");
			lcd_string("HOT");	
			uart0_tx_string("LED status: Red\r\n");
			for(i=0;i<3;i++)
			{
				IOCLR0=1<<(17+i);
				delay_ms(100);
				IOSET0=1<<(17+i);
				delay_ms(100);
			}
		}
		else if(light>60)
		{	uart0_tx_string("DARK\r\n");
			lcd_string("DARK");
			uart0_tx_string("LED status: Yellow\r\n");
			IOSET0=LED1|LED3;
			IOCLR0=LED2;
		}
		else if(rain==0)
		{	uart0_tx_string("Rain\r\n");
			lcd_string("Rain");
			uart0_tx_string("LED status: Yellow\r\n");
			IOSET0=LED1|LED3;
			IOCLR0=LED2;
		}
		else
		{	uart0_tx_string("Safe\r\n");
			lcd_string("Safe");
			uart0_tx_string("LED status: Green\r\n");
			IOSET0=LED2|LED3;
			IOCLR0=LED1;
		}

		delay_sec(3);

	}
	
}