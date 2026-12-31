/*
 * Ultrasonic.c
 *
 *  Created on: Jun 20, 2023
 *      Author: Lap Smart
 */
#include "Ultrasonic.h"
#include "common_macros.h"
#include "gpio.h"
#include "icu.h"
#include <avr/io.h>
#include <util/delay.h>
uint16 g_Time=0;
uint16 g_Distance=0;
uint16 g_Edge=0;
void Ultrasonic_init(void)
{
	Icu_ConfigType Icu_Clock_Edge={F_CPU_8,RISING};
	Icu_init(&Icu_Clock_Edge);
    Icu_setCallBack(Ultrasonic_edgeProcessing);
    GPIO_setupPinDirection(PORTB_ID,PIN5_ID, PIN_OUTPUT);//the direction for the trigger pin as output pin
    GPIO_setupPinDirection(PORTD_ID,PIN6_ID, PIN_INPUT);
}
void Ultrasonic_Trigger(void)
{
	//_delay_us(10);
	GPIO_writePin(PORTB_ID,PIN5_ID,LOGIC_HIGH);
	_delay_us(10);
	GPIO_writePin(PORTB_ID,PIN5_ID,LOGIC_LOW);
}
uint16 Ultrasonic_readDistance(void)
{

	Ultrasonic_Trigger();
	g_Distance=(uint16)(((g_Time)/(58.8)));
	return g_Distance;
}
void Ultrasonic_edgeProcessing(void)
{

	if(g_Edge==0)
	{
		TCNT1=0;
	Icu_setEdgeDetectionType(FALLING);//detected Rising edge
	g_Edge=1;
	}
	else if (g_Edge==1)
	{
		g_Time=Icu_getInputCaptureValue();
		Icu_setEdgeDetectionType(RISING);//detected falling edge
			g_Edge=0;
	}


}

