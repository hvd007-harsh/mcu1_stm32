#include <string.h>
#include "stm32fr01xx.h"

char msg[1024] = "UART Tx testing...\n\r";

USART_Handle_t usart1_handle;

void USART1_Init(void){
	usart1_handle.pUSARTx = USART1;
	usart1_handle.USART_Config.USART_Baud= USART_STD_BAUD_115200;
	usart1_handle.USART_Config.USART_HWFlowControl  = USART_HW_FLOW_CTRL_NONE;
	usart1_handle.USART_Config.USART_Mode = USART_MODE_ONLY_TX;
	usart1_handle.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;
	usart1_handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;
	usart1_handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
	USART_Init(&usart1_handle);
}

void USART1_GPIOInit(void)
{
	GPIO_Handle_t usart_gpios;
	usart_gpios.pGPIOx = GPIOA;
	usart_gpios.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_ALTFN;
	usart_gpios.GPIO_PinConfg.GPIO_Outtype = GPIO_OP_TYPE_PP;
	usart_gpios.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_PIN_PU;
	usart_gpios.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
	usart_gpios.GPIO_PinConfg.GPIO_Alt_fun = 7;

	//USART2 Tx
	usart_gpios.GPIO_PinConfg.GPIO_PinNumber  = GPIO_PIN_NO_2;
	GPIO_Init(&usart_gpios);

	//USART2 Rx
	usart_gpios.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_3;
	GPIO_Init(&usart_gpios);
}


void delay(void){
	for(uint32_t i =0; i< 500000/2 ; i++);
}

int main(void){

	USART1_GPIOInit();

	USART1_Init();

	USART_PeripheralControl(USART1,ENABLE);

	while(1){
		//wait till the button is pressed
		// to avoid button de-bouncing related issues 200ms of delay
		//delay();
		USART_SendData(&usart1_handle,(uint8_t*)msg,strlen(*msg));
	}
}
