/*
 * 003ledbutton_ext.c
 *
 *  Created on: 18-Jul-2022
 *      Author: harsh
 */


#include "stm32fr01xx.h"


#define HIGH 1
#define LOW  0
#define BTN_PRESSED LOW
void delay(void){
	for(int i =0;i <= 500000/2; i++);
}
int main (void){
     GPIO_Handle_t GpioLed,GpioBtn;
     GpioLed.pGPIOx = GPIOA;
     GpioLed.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_6;
     GpioLed.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_OUT;
     GpioLed.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
     GpioLed.GPIO_PinConfg.GPIO_Outtype = GPIO_OP_TYPE_PP;
     GpioLed.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_NO_PUPD;

     GPIO_PeriClockControl(GPIOA,ENABLE);
     GPIO_Init(&GpioLed);


     //this btn is gpio configuration
     GpioBtn.pGPIOx = GPIOC;
     GpioBtn.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_1;
     GpioBtn.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_IN;
     GpioBtn.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
     GpioBtn.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_PIN_PU;

     GPIO_PeriClockControl(GPIOC,ENABLE);
     GPIO_Init(&GpioBtn);
     while(1){
    	 if(GPIO_ReadFromInputPin(GPIOC,GPIO_PIN_NO_1) == BTN_PRESSED)
    	 		{
    	 			delay();
    	 			GPIO_ToggleOutputPin(GPIOA,GPIO_PIN_NO_6);
           }
     }
     return 0;
}


