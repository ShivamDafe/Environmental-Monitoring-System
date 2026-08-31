#include"header.h"

void delay_sec(unsigned int sec)
{
	T0PR=15000000-1;        //set value as per user requirement
	T0PC=0;        
	T0TC=0;
	T0TCR=0X02;       		//restart timer
	T0TCR=0X01;       		//start timer
	while(T0TC<sec); 	 	//check condition
	T0TCR=0X00;       		//stop timer
}

void delay_ms(unsigned int ms)
{
	T0PR=15000-1;
	T0TC=0;
	T0PC=0;
	T0TCR=0X02;
	T0TCR=0X01;
	while(T0TC<ms);
	T0TCR=0X00;
}
