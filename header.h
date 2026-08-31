#include<lpc21xx.h>
#include<stdio.h>
typedef unsigned int u32;
typedef unsigned char u8;

//Delay//
void delay_sec(unsigned int );
void delay_ms(unsigned int);

//LCD//
void lcd_init(void);
void lcd_data(unsigned char );
void lcd_cmd(unsigned char );
void lcd_string(char *);
void lcd_integer(int);
void lcd_float(float );

//Uart0//
void uart0_init(unsigned int);
void uart0_tx(unsigned char);
unsigned char uart0_rx(void);
void uart0_tx_string(char *);
void uart0_rx_string(char *,int);
void uart0_integer(int);
void uart0_float(float);


//ADC//
void adc_init(void);
unsigned int adc_read(unsigned char );

//Timer Interrupt//

//Uart Interrupt//

//EXT Interrupt//

//I2C//
void i2c_init(void);
void i2c_send(u8,u8,u8);
u8 i2c_receive(u8,u8);
void i2c_detect(void);
