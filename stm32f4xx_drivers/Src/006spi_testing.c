/*
 * spi_testing.c
 *
 *  Created on: 09-Aug-2022
 *      Author: harsh
 */

#include<string.h>
#include"stm32fr01xx.h"


//SPI2
//PB15 -> MOSI
//PB14 -> MISO
//PB13 ->SCLK
//PB12 -> NSS
//ALT function mode : 5

void SPI2_GPIOInits (void)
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
	SPIPins.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_7;
	GPIO_Init(&SPIPins);

	//MISO
	SPIPins.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_6;
	GPIO_Init(&SPIPins);

	//NSS
	SPIPins.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_6;
	GPIO_Init(&SPIPins);


}
void SPI2_Inits(void){
	SPI_Handle_t SPI1handle;
	SPI1handle.pSPIx = SPI1;
	SPI1handle.SPI_Config.SPI_BusConfig= SPI_CONFIG_FD;
	SPI1handle.SPI_Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI1handle.SPI_Config.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV2; //generate sclk of 8MHz
	SPI1handle.SPI_Config.SPI_DFF = SPI_DFF_BIT8;
	SPI1handle.SPI_Config.SPI_CPOL = SPI_CPOL_HIGH;
	SPI1handle.SPI_Config.SPI_CPHA = SPI_CPHA_LOW;
	SPI1handle.SPI_Config.SSM = SPI_SSM_EN;//software slave management enabled for NSS pin

	SPI_Init(&SPI1handle);

}
int main (){

	char user_data[] = "Hello world";

	//this function is used to initialize the GPIO pins to behave as SPI2 pins
	SPI2_GPIOInits();

	//This function is used to initialize the SPI2 peripheral parameters
	SPI2_Inits();

	SPI_SSIconfig(SPI1, ENABLE);

	SPI_PeripheralControl(SPI1, ENABLE);
	//to send data
	SPI_SendData(SPI1,(uint8_t*)user_data,strlen(user_data));

//	//lets confirm SPI is not busy
//	while( SPI_GetFlagStatus(SPI2,SPI_BUSY_FLAG) );

	SPI_PeripheralControl(SPI1, DISABLE);

	while(1);

	return 0;

}
