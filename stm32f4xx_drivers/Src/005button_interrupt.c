/*
 * 005button_interrupt.c
 *
 *  Created on: 27-Jul-2022
 *      Author: harsh
 */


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
     GpioBtn.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_IT_FT;
     GpioBtn.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
     GpioBtn.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_PIN_PU;

     GPIO_PeriClockControl(GPIOC,ENABLE);
     GPIO_Init(&GpioBtn);
 //IRQ Configuration

     GPIO_IRQPriorityConfig(IRQ_NO_EXTI1,NVIC_IRQ_PRI15);
     GPIO_IRQInterruptConfig(IRQ_NO_EXTI1,ENABLE);

  while(1);

}

void EXTI1_IRQHandler(void)
{
	GPIO_IRQHandling(GPIO_PIN_NO_5);// Clear the pending event
	GPIO_ToggleOutputPin(GPIOD,ENABLE);
}
