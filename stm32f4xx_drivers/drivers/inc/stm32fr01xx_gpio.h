/*
 * stm32fr07xx.h
 *
 *  Created on: 30-Jun-2022
 *      Author: harsh
 */

#ifndef INC_STM32FR01XX_GPIO_H_
#define INC_STM32FR01XX_GPIO_H_

#include <stdint.h>
#include"stm32fr01xx.h"

typedef struct {
	    uint8_t GPIO_PinNumber;
	    uint8_t GPIO_Mode;
	    uint8_t GPIO_Speed;
	    uint8_t GPIO_Pull_up_down;
	    uint8_t GPIO_Outtype;
	    uint8_t GPIO_Alt_fun;
	} GPIO_PinConfg_t ;

typedef struct {
		GPIO_RegDef_t * pGPIOx;
		GPIO_PinConfg_t GPIO_PinConfg;
	}GPIO_Handle_t;


/*
 * @GPIO_PIN_NUMBERS
 * GPIO pin numbers
 */
#define GPIO_PIN_NO_0 0
#define GPIO_PIN_NO_1 1
#define GPIO_PIN_NO_2 2
#define GPIO_PIN_NO_3 3
#define GPIO_PIN_NO_4 4
#define GPIO_PIN_NO_5 5
#define GPIO_PIN_NO_6 6
#define GPIO_PIN_NO_7 7
#define GPIO_PIN_NO_8 8
#define GPIO_PIN_NO_9 9
#define GPIO_PIN_NO_10 10
#define GPIO_PIN_NO_11 11
#define GPIO_PIN_NO_12 12
#define GPIO_PIN_NO_13 13
#define GPIO_PIN_NO_14 14
#define GPIO_PIN_NO_15 15
/*
 * @GPIO_PIN_MODES
 * GPIO pin possible modes
 */
#define GPIO_MODE_IN  0
#define GPIO_MODE_OUT 1
#define GPIO_MODE_ALTFN  2
#define GPIO_MODE_ANALOG 3
#define GPIO_MODE_IT_FT  4
#define GPIO_MODE_IT_RT  5
#define GPIO_MODE_IT_RFT 6

/*
 * GPIO pin possible output types
 */
#define GPIO_OP_TYPE_PP 0
#define GPIO_OP_TYPE_OD 1

/*
 * GPIO pin possible output speeds
 */
#define GPIO_SPEED_LOW 0
#define GPIO_SPEED_MEDIUM 1
#define GPIO_SPEED_FAST 2
#define GPIO_SPEED_HIGH 3

	/*
	 * GPIO pin pull up AND pull down configuration macros
	 */
	#define GPIO_NO_PUPD   		0
	#define GPIO_PIN_PU			1
	#define GPIO_PIN_PD			2

//GPIO_DeInit and Init
 void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
 void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);
 // Peripheral Clock
 void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx , uint8_t EnOrDi);

 //WriteandRead From Input
 uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
 uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
 void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber,uint8_t Value);
 void GPIO_WriteToOutputPort(GPIO_RegDef_t*pGPIOx, uint16_t Value);
 void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);


 //IRQ_Handling and ISR Handling
 void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnOrDi);
 void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
 void GPIO_IRQHandling(uint8_t PinNumber);

#endif /* INC_STM32FR01XX_GPIO_H_ */
