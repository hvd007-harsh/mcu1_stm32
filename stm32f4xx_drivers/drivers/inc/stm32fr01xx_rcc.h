/*
 * stm32fr01xx_rcc.h
 *
 *  Created on: 18-Jan-2023
 *      Author: harsh
 */

#ifndef INC_STM32FR01XX_RCC_H_
#define INC_STM32FR01XX_RCC_H_


#include "stm32fr01xx.h"

//This returns the APB1 ClockValue
uint32_t RCC_GetPCLK1Value(void);


//This returns the APB2 ClockValue
uint32_t RCC_GetPCLK2Value(void);


uint32_t RCC_GetPLLOutputClock(void);

#endif /* INC_STM32FR01XX_RCC_H_ */
