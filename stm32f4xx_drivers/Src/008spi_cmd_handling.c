/*
 * 008spi_cmd_handling.c
 *
 *  Created on: 16-Aug-2022
 *      Author: harsh
 */


/*
 * spi_testing.c
 *
 *  Created on: 09-Aug-2022
 *      Author: harsh
 */
#include<stdio.h>
#include<string.h>
#include"stm32fr01xx.h"


extern void initialise_monitor_handles();

//Command codes
#define COMMAND_LED_CTRL    0x50U
#define COMMAND_SENSOR_READ 0x51U
#define COMMAND_LED_READ    0x52U
#define COMMAND_PRINT       0x53U
#define COMMAND_ID_READ     0x54U

#define LED_ON  1
#define LED_OFF 0

//arduino analog pins
#define ANALOG_PIN0 0
#define ANALOG_PIN1 1
#define ANALOG_PIN2 2
#define ANALOG_PIN3 3
#define ANALOG_PIN4 4
//arduino Led
#define LED_PIN 9


//SPI1
//PB15 -> MOSI
//PB14 -> MISO
//PB13 ->SCLK
//PB12 -> NSS
//ALT function mode : 5

void delay(void){
	for(uint32_t i =0 ; i < 500000/2; i++);
}


void SPI1_GPIOInits (void)
{
	GPIO_Handle_t SPIPins;
	SPIPins.pGPIOx = GPIOA;
	SPIPins.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfg.GPIO_Alt_fun = 5;
	SPIPins.GPIO_PinConfg.GPIO_Outtype = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;


	//SCLK
	SPIPins.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_5;
	GPIO_Init(&SPIPins);

	//MOSI
	SPIPins.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_6;
	GPIO_Init(&SPIPins);

	//MISO
	SPIPins.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_7;
	GPIO_Init(&SPIPins);



//	SPIPins.pGPIOx = GPIOB;
//	SPIPins.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_ALTFN;
//	SPIPins.GPIO_PinConfg.GPIO_Alt_fun = 5;
//	SPIPins.GPIO_PinConfg.GPIO_Outtype = GPIO_OP_TYPE_PP;
//	SPIPins.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_NO_PUPD;
//	SPIPins.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
//	//NSS
	SPIPins.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_9;
	GPIO_Init(&SPIPins);


}
void SPI1_Inits(void){
	SPI_Handle_t SPI1handle;
	SPI1handle.pSPIx = SPI1;
	SPI1handle.SPI_Config.SPI_BusConfig = SPI_CONFIG_FD;
	SPI1handle.SPI_Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI1handle.SPI_Config.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV32; //generate sclk of 8MHz
	SPI1handle.SPI_Config.SPI_CPOL = SPI_CPOL_LOW;
	SPI1handle.SPI_Config.SPI_CPHA = SPI_CPHA_LOW;
	SPI1handle.SPI_Config.SSM = SPI_SSM_DI;//software slave management enabled for NSS pin

	SPI_Init(&SPI1handle);

}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GpioBtn,GpioLed;

	  //this btn is gpio configuration
	     GpioBtn.pGPIOx = GPIOC;
	     GpioBtn.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_13;
	     GpioBtn.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_IN;
	     GpioBtn.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
	     GpioBtn.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_NO_PUPD;



	     GPIO_Init(&GpioBtn);

         GpioLed.pGPIOx = GPIOA;
	     GpioLed.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_5;
	     GpioLed.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_OUT;
	     GpioLed.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
	     GpioLed.GPIO_PinConfg.GPIO_Outtype = GPIO_OP_TYPE_OD;
	     GpioLed.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_NO_PUPD;


	    GPIO_PeriClockControl(GPIOD,ENABLE);

	    GPIO_Init(&GpioLed);
}


uint8_t SPI_VerifyResponse(uint8_t ackbyte)
{
	if(ackbyte == (uint8_t)0X0)
	{
		//ack
		return 1;
	}
	return 0;
}
int main (){

	uint8_t dummy_write = 0xFFU;
    uint8_t dummy_read;

    initialise_monitor_handles();

    printf("Application is running \n");
    //enable the SPI1 peripheral
  	SPI_PeripheralControl(SPI1, ENABLE);

	GPIO_ButtonInit();

	//this function is used to initialize the GPIO pins to behave as SPI1 pins
	SPI1_GPIOInits();

	//This function is used to initialize the SPI1 peripheral parameters
	SPI1_Inits();


	printf("SPI Init.done \n");
	/*
	 * making SSOE 1 does NSS output enable
	 * The NSS Pin is automatically managed by the hardware
	 * i.e. when SPI = 1 , NSS will be pulled to low
	 * and NSS pin will be high when SPE = 0
	 */

	SPI_SSOEConfig(SPI1,ENABLE);

while(1){

	while( GPIO_ReadFromInputPin(GPIOC,GPIO_PIN_NO_13));
//to avoid button de-bouncing related issues 200ms of delay
  delay();



//1.CMD_LED_CTRL <pin no(1)> <value(1)>

	uint8_t commandcode= COMMAND_LED_CTRL;
	uint8_t ackbyte;
	uint8_t args[2];

	//send command
	SPI_SendData(SPI1, &commandcode, 1);

	//do dummy read to clear off the RXNE
//	SPI_RecieveData(SPI1, &dummy_read, 1);
	SPI_RecieveData(SPI1,&dummy_read,1);

//read the ack byte recieved

//Send some dummy bits 1byte to fetch the response from the slave
	//send command
    SPI_SendData(SPI1,&dummy_write, 1);

	//do read
	SPI_RecieveData(SPI1, &ackbyte, 1);

if(SPI_VerifyResponse(ackbyte))
	{
		args[0] = LED_PIN;
		args[1] = LED_ON;

		//send arguments
		SPI_SendData(SPI1, args,2);
		//dummy read
		SPI_RecieveData(SPI1,args,2);
		printf("COMMAND_LED_CTRL Executed \n");
	}
    //end of COMMAND_LED_CTRL


	//2. CMD_SENSOR_READ  <analog pin number(1) >


	//wait till button is pressed;
	while( GPIO_ReadFromInputPin(GPIOC,GPIO_PIN_NO_13));

	//to avoid button de-bouncing related issues 200ms of delay
	delay();

	commandcode = COMMAND_SENSOR_READ;

	//send command

	SPI_SendData(SPI1, &commandcode, 1);

	//do dummy read to clear off the RXNE

	SPI_RecieveData(SPI1, &dummy_read, 1);


	//send some dummy byte to fetch the response from the slave

	SPI_SendData(SPI1,&dummy_write,1);


	//read the ack byte recieved

	SPI_RecieveData(SPI1, &ackbyte, 1);

	if(SPI_VerifyResponse(ackbyte))
	{
		args[0] = ANALOG_PIN0;

		//send arguments
		SPI_SendData(SPI1,args, 1);

		//do dummy read to clear off the RXNE
		SPI_RecieveData(SPI1,&dummy_read,1);


		delay();


		SPI_SendData(SPI1,&dummy_write, 1);

		uint8_t analog_read;

		SPI_RecieveData(SPI1,&analog_read,1);
		printf("COMMAND_SENSOR_READ %d\n",analog_read);
}

	//3.CMD_LED_READ <pin no(1)>

	//wait till button is pressed
	while( GPIO_ReadFromInputPin(GPIOC,GPIO_PIN_NO_13));

	//to avoid button de-bouncing related issues 200ms of delay
	delay();

	commandcode= COMMAND_LED_READ;
	//send command

	SPI_SendData(SPI1, &commandcode, 1);

	//do dummy read to clear off the RXNE
	SPI_RecieveData(SPI1,&dummy_read, 1);

	//Send some dummy byte to fetch the response from the slave

	SPI_SendData(SPI1, &dummy_write, 1);

	SPI_RecieveData(SPI1, &ackbyte, 1);

	if( SPI_VerifyResponse(ackbyte))
	{
				args[0] = LED_PIN;

				//send arguments
				SPI_SendData(SPI1,args,1); //sending one byte of

				//do dummy read to clear off the RXNE
				SPI_RecieveData(SPI1,&dummy_read,1);

				//insert some delay so that slave can ready with the data
				delay();

				//Send some dummy bits (1 byte) fetch the response from the slave
				SPI_SendData(SPI1,&dummy_write,1);

				uint8_t led_status;
				SPI_RecieveData(SPI1,&led_status,1);
				printf("COMMAND_READ_LED %d\n",led_status);

	}

			//4. CMD_PRINT 		<len(2)>  <message(len) >

			//wait till button is pressed
			while( GPIO_ReadFromInputPin(GPIOC,GPIO_PIN_NO_13) );

			//to avoid button de-bouncing related issues 200ms of delay
			delay();

			commandcode = COMMAND_PRINT;

			//send command
			SPI_SendData(SPI1,&commandcode,1);

			//do dummy read to clear off the RXNE
			SPI_RecieveData(SPI1,&dummy_read,1);

			//Send some dummy byte to fetch the response from the slave
			SPI_SendData(SPI1,&dummy_write,1);

			//read the ack byte received
			SPI_RecieveData(SPI1,&ackbyte,1);

			uint8_t message[] = "Hello ! How are you ??";
	if( SPI_VerifyResponse(ackbyte))
			{
				args[0] = strlen((char*)message);

				//send arguments
				SPI_SendData(SPI1,args,1); //sending length

				//do dummy read to clear off the RXNE
				SPI_RecieveData(SPI1,&dummy_read,1);

				delay();

				//send message
				for(int i = 0 ; i < args[0] ; i++){
					SPI_SendData(SPI1,&message[i],1);
					SPI_RecieveData(SPI1,&dummy_read,1);
				}

				printf("COMMAND_PRINT Executed \n");

	}

			//5. CMD_ID_READ
			//wait till button is pressed
			while(  GPIO_ReadFromInputPin(GPIOC,GPIO_PIN_NO_13) );

			//to avoid button de-bouncing related issues 200ms of delay
			delay();

			commandcode = COMMAND_ID_READ;

			//send command
			SPI_SendData(SPI1,&commandcode,1);

			//do dummy read to clear off the RXNE
			SPI_RecieveData(SPI1,&dummy_read,1);

			//Send some dummy byte to fetch the response from the slave
			SPI_SendData(SPI1,&dummy_write,1);

			//read the ack byte received
			SPI_RecieveData(SPI1,&ackbyte,1);

			uint8_t id[11];
			uint32_t i=0;
	if( SPI_VerifyResponse(ackbyte))
		{
				//read 10 bytes id from the slave
				for(  i = 0 ; i < 10 ; i++)
				{
					//send dummy byte to fetch data from slave
					SPI_SendData(SPI1,&dummy_write,1);
					SPI_RecieveData(SPI1,&id[i],1);
				}

				id[10] = '\0';

				printf("COMMAND_ID : %s \n",id);

		}

			//lets confirm SPI is not busy
			while( SPI_GetFlagStatus(SPI1,SPI_BUSY_FLAG) );

			//Disable the SPI1 peripheral
			SPI_PeripheralControl(SPI1,DISABLE);

			printf("SPI Communication Closed\n");
	}


	return 0;

}
