/*
 * 001ledtoggle.c
 *
 *  Created on: 06-Jul-2022
 *      Author: harsh
 */

#include "stm32fr01xx.h"

void delay(void){
	for(uint32_t i = 0;i<500000; i++);
}

int main (void){
     GPIO_Handle_t GpioLed;
     GpioLed.pGPIOx = GPIOA;
     GpioLed.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_5;
     GpioLed.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_OUT;
     GpioLed.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
     GpioLed.GPIO_PinConfg.GPIO_Outtype = GPIO_OP_TYPE_OD;
     GpioLed.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_NO_PUPD;


     GPIO_PeriClockControl(GPIOA,ENABLE);
     GPIO_Init(&GpioLed);

     while(1){
    	 GPIO_ToggleOutputPin(GPIOA,GPIO_PIN_NO_5);
    	 delay();
     }
     return 0;
}
