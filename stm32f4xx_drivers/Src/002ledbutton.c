/*
 * 002ledbutton.c
 *
 *  Created on: 16-Jul-2022
 *      Author: harsh
 */


#include "stm32fr01xx.h"


#define HIGH 1
#define BTN_PRESSED HIGH

int main (void){
     GPIO_Handle_t GpioLed,GpioBtn;
     GpioLed.pGPIOx = GPIOA;
     GpioLed.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_5;
     GpioLed.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_OUT;
     GpioLed.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
     GpioLed.GPIO_PinConfg.GPIO_Outtype = GPIO_OP_TYPE_PP;
     GpioLed.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_NO_PUPD;

     GPIO_PeriClockControl(GPIOA,ENABLE);
     GPIO_Init(&GpioLed);


     //this btn is gpio configuration
     GpioBtn.pGPIOx = GPIOC;
     GpioBtn.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_13;
     GpioBtn.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_IN;
     GpioBtn.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
     GpioBtn.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_NO_PUPD;

     GPIO_PeriClockControl(GPIOC,ENABLE);
     GPIO_Init(&GpioBtn);
     while(1){
    	 if(GPIO_ReadFromInputPin(GPIOC,GPIO_PIN_NO_13) == BTN_PRESSED)
    	 		{
    	 			//delay();
    	 			GPIO_ToggleOutputPin(GPIOA,GPIO_PIN_NO_5);
    	 		}
     }
     return 0;
}
