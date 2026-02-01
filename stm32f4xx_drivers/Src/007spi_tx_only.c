/*
 * spi_testing.c
 *
 *  Created on: 09-Aug-2022
 *      Author: harsh
 */

#include<string.h>
#include"stm32fr01xx.h"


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

//	//NSS
	SPIPins.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_6;
	GPIO_Init(&SPIPins);


}
void SPI1_Inits(void){
	SPI_Handle_t SPI1handle;
	SPI1handle.pSPIx = SPI1;
	SPI1handle.SPI_Config.SPI_BusConfig= SPI_CONFIG_FD;
	SPI1handle.SPI_Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI1handle.SPI_Config.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV4; //generate sclk of 8MHz
	SPI1handle.SPI_Config.SPI_DFF = SPI_DFF_BIT8;
	SPI1handle.SPI_Config.SPI_CPOL = SPI_CPOL_LOW;
	SPI1handle.SPI_Config.SPI_CPHA = SPI_CPHA_LOW;
	SPI1handle.SPI_Config.SSM = SPI_SSM_DI;//software slave management enabled for NSS pin

	SPI_Init(&SPI1handle);

}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GpioBtn;

	  //this btn is gpio configuration
	     GpioBtn.pGPIOx = GPIOC;
	     GpioBtn.GPIO_PinConfg.GPIO_PinNumber = GPIO_PIN_NO_13;
	     GpioBtn.GPIO_PinConfg.GPIO_Mode = GPIO_MODE_IN;
	     GpioBtn.GPIO_PinConfg.GPIO_Speed = GPIO_SPEED_FAST;
	     GpioBtn.GPIO_PinConfg.GPIO_Pull_up_down = GPIO_NO_PUPD;

	     GPIO_PeriClockControl(GPIOC,ENABLE);
	     GPIO_Init(&GpioBtn);
}
int main (){

	char user_data[] = "Hello world";


	GPIO_ButtonInit();

	//this function is used to initialize the GPIO pins to behave as SPI1 pins
	SPI1_GPIOInits();

	//This function is used to initialize the SPI1 peripheral parameters
	SPI1_Inits();

	/*
	 * making SSOE 1 does NSS output enable
	 * The NSS Pin is automatically managed by the hardware
	 * i.e. when SPI = 1 , NSS will be pulled to low
	 * and NSS pin will be high when SPE = 0
	 */

	SPI_SSOEConfig(SPI1,ENABLE);

while(1){

	while(!GPIO_ReadFromInputPin(GPIOC,GPIO_PIN_NO_13));

  delay();
	SPI_PeripheralControl(SPI1, ENABLE);
	//first_send_data
	uint8_t datalen = strlen(user_data);
	SPI_SendData(SPI1,&datalen,1);

	//to send data
	SPI_SendData(SPI1,(uint8_t*)user_data,strlen(user_data));

	//lets confirm SPI is not busy
	while( SPI_GetFlagStatus(SPI1,SPI_BUSY_FLAG) );

	SPI_PeripheralControl(SPI1, DISABLE);

}

	return 0;

}
