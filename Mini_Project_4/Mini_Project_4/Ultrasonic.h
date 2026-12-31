/*
 * Ultrasonic.h
 *
 *  Created on: Jun 20, 2023
 *      Author: Lap Smart
 */

#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

#include "std_types.h"
//extern void (*g_ptr_Icu)(void)=NULL_PTR;
void Ultrasonic_init(void);
void Ultrasonic_Trigger(void);
uint16 Ultrasonic_readDistance(void);
void Ultrasonic_edgeProcessing(void);


#endif /* ULTRASONIC_H_ */
