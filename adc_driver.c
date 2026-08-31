#include"header.h"

void adc_init(void)
{
	PINSEL1 |=0X15400000;        //(p0.27 to p0.30) as ADC channel
	ADCR=0X00200400;             //power ON adc & set ADC clock divider
}

#define DONE ((ADDR>>31)&1)
unsigned int adc_read(unsigned char ch_num)
{
	unsigned int result;
	
	ADCR |= (1<<ch_num);           //Select analog i/p channel of ADC
	ADCR |= (1<<24);               //Start ADC conversion
	while(DONE==0);           //Wait until conversion complete
	ADCR &= ~(1<<24);            //stop ADC conversion
	ADCR &= ~(1<<ch_num);        //Release channel
	
  result=(ADDR>>6)& 0x3FF;       //extract 10 bit result
	return result;
}

