/*
 * 0102c_master_tx_testing.c
 *
 *  Created on: 26-Oct-2022
 *      Author: harsh
 */

#include<stdio.h>
#include<string.h>
#include"stm32fr01xx.h"



extern void initialise_monitor_handles();


//Flag variables
uint8_t rxComplt = RESET;

#define MY_ADDR 0x61
#define SLAVE_ADDR 0x68
void delay(void){
	for(uint32_t i =0 ; i < 500000/2; i++);
}

I2C_Handle_t I2C1Handle;

//rcv_buffer
uint8_t rcv_buf [32];


//some data
/*
 * PB8 -> SCL
 * PB9 -> SDA
 *
 * The arduino sketch is written using arduino Wire Library.The Wire Library has limitation
 */


//PB6-> SCL
//PB9->SDA


void I2C1_GPIOInits (void)
{
	GPIO_Handle_t I2CPins;
	I2CPins.pGPIOx = GPIOB;
	I2CPins.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_ALTFN;
	I2CPins.GPIO_PinConfg.GPIO_Outtype = GPIO_OP_TYPE_OD;
	I2CPins.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_PIN_PU;
	I2CPins.GPIO_PinConfg.GPIO_Alt_fun = 4;
	I2CPins.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;

	//scl
	I2CPins.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_8;
	GPIO_Init(&I2CPins);

	//sda
	I2CPins.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_9;
	GPIO_Init(&I2CPins);

}

///
////
//@func I2C1_Inits
//@method enabling all the I2C_Config
//@return I2CHandle
//
//
///

void I2C1_Inits(void){
 I2C1Handle.pI2Cx  =I2C1;
 I2C1Handle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
 I2C1Handle.I2C_Config.I2C_DeviceAddress = MY_ADDR;
 I2C1Handle.I2C_Config.I2CFMDutyCycle = I2C_FM_DUTY_2;
 I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;

 I2C_Init(&I2C1Handle);

}

void GPIO_ButtonInit(void)
{
	     GPIO_Handle_t GpioBtn;	    //this btn is gpio configuration
	     GpioBtn.pGPIOx = GPIOC;
	     GpioBtn.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_13;
	     GpioBtn.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_IN;
	     GpioBtn.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
	     GpioBtn.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_NO_PUPD;



	     GPIO_Init(&GpioBtn);
}

/*
 * EV5 SB=1
 * EV6 ADDR= 1
 * EV7 RXNE =1
 *
 *
 * ACK = 0
 * STOP =1
 * read DR  data 5
 *
 *
 *
 *  read DR data 6
 *  NACK
 */



int main(void){

	uint8_t commandcode;

	uint8_t len;

	//Initialize monitor handles
	//initialise_monitor_handles();

	//printf("Application is running \n");

	//I2C Pin Inits
	GPIO_ButtonInit();

	I2C1_GPIOInits();

	//I2C Peripherals
	I2C1_Inits();

	//I2C IRQ Configuration
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER, ENABLE);

	//enable the i2c peripherals
	I2C_PeripheralControl(I2C1,ENABLE);



	//receiving Programming from here

//	for infinite loop:
	while(1){

		//wait till button is pressed
		while(!GPIO_ReadFromInputPin(GPIOC,GPIO_PIN_NO_13));

		//to avoid button de-bouncing related issues 200ms of delay

		commandcode = 0x51;

		I2C_MasterSendData(&I2C1Handle, &commandcode, 1, SLAVE_ADDR);

		I2C_MasterRecieveData(&I2C1Handle,&len,1,SLAVE_ADDR);

		commandcode = 0x52;

		I2C_MasterSendData(&I2C1Handle, &commandcode, 1, SLAVE_ADDR);

		I2C_MasterRecieveData(&I2C1Handle,&commandcode,1, SLAVE_ADDR);


		rxComplt = RESET;

		while(rxComplt != SET)

		rcv_buf[len+1] = '\0';

		printf("DATA: %s",rcv_buff);

		rxComplt = RESET;
	}



}

void I2C1_EV_IRQHandler(void)
{
	I2C_EV_IRQHandling(&I2C1Handle);
}

void I2C1_ER_IRQHandler(void)
{
	I2C_ER_IRQHandling(&I2C1Handle);
}

void I2C_ApplicationEventCallback(I2C_Handle_t *pHandle,uint8_t AppEv){
	if(AppEv == I2C_EV_TX_CMPLT)
	{
		printf('Tx is completed\n');
	}
	else if(AppEv == I2C_EV_RX_CMPLT)
	{
		printf("RX is completed\n");
		rxComplt = RESET;
	}
	else if(AppEv == I2C_ERROR_AF)
	{
		printf("Error:Ack Failure");
		//in master ack failure happens when slave fails to send ack for the byte
		//sent from the master.
		I2C_CloseSendData(I2C1);

		//generate the stop condition to release the bus
		I2C_GenerateStopCondition(I2C1);

		while(1);
	}
}
