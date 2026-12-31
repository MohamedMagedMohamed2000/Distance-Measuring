/*
 * main.c
 *
 *  Created on: Jun 20, 2023
 *      Author: Lap Smart
 */
#include "gpio.h"
#include "common_macros.h"
#include "lcd.h"
#include "Ultrasonic.h"
#include "icu.h"
#include "util/delay.h"
#include <avr/io.h>

void Disply_Distance(uint16 Copy_Distance)
{
   if(Copy_Distance <10)
   {
	   LCD_moveCursor(0,10);
	   LCD_intgerToString(Copy_Distance);
	   LCD_moveCursor(0,11);
	  LCD_displayString(" ");
   }
    if(Copy_Distance>=10 && Copy_Distance<100)
   {
	   LCD_moveCursor(0,10);
	   LCD_intgerToString(Copy_Distance);
	  LCD_moveCursor(0,12);
	   LCD_displayString(" ");
   }
    if(Copy_Distance>=100 && Copy_Distance<1000)
   {
	   LCD_moveCursor(0,10);
	   LCD_intgerToString(Copy_Distance);
   }
}
int main(void)
{
	uint16 Dis=0;
	SET_BIT(SREG,7);
	LCD_init();
	LCD_displayStringRowColumn(0,1,"Distance=");
	Ultrasonic_init();
	LCD_displayStringRowColumn(0,13,"cm");
	while(1)
	{
		Dis=Ultrasonic_readDistance();
		Disply_Distance(Dis);
	}

}
