/*
 * stm32fr01xx_spi.c
 *
 *  Created on: 05-Aug-2022
 *      Author: harsh
 */
#include "stm32fr01xx_spi_driver.h"

static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_ovr_err_interrupt_handler(SPI_Handle_t *pSPIHandle);

/*********************************************************************
 * @fn      		  - SPI_PeriClockControl
 *
 * @brief             -
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -
 *
 * @Note              -
 */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi) {

	if (EnorDi == ENABLE) {
		if (pSPIx == SPI1) {
			SPI1_PCLK_EN();
		} else if (pSPIx == SPI2) {
			SPI2_PCLK_EN();
		} else if (pSPIx == SPI3) {
			SPI3_PCLK_EN();
		}

	} else {
		//TODO
	}
}

void SPI_Init(SPI_Handle_t *pSPIHandle) {
	//peripheral clock enable
	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

	//first lets configure the SPI_CR1 register
	uint32_t tempreg = 0;

	//1.configure the device mode

	tempreg |= pSPIHandle->SPI_Config.SPI_DeviceMode << SPI_CR1_MSTR;

	//2.Configure the bus config
	if (pSPIHandle->SPI_Config.SPI_BusConfig == SPI_CONFIG_FD) {
		//Bidi mode should be cleared
		tempreg &= ~(1 << SPI_CR1_BIDIMODE);
	} else if (pSPIHandle->SPI_Config.SPI_BusConfig == SPI_CONFIG_HD) {
		//Bidi mode should be set
		tempreg |= ~(1 << SPI_CR1_BIDIMODE);
	} else if (pSPIHandle->SPI_Config.SPI_BusConfig == SPI_CONFIG_SIMPLEX_RXONLY) {
		//BIDI mode should be cleared
		tempreg &= ~(1 << SPI_CR1_BIDIMODE);
		//RxOnly bit must be set
		tempreg |= (1 << SPI_CR1_RXONLY);
	}
	//3.Configure the spi serial clock speed (baud rate)
	tempreg |= pSPIHandle->SPI_Config.SPI_BusConfig << SPI_CR1_BR;
	//4.Configure the DFF
	tempreg |= pSPIHandle->SPI_Config.SPI_DFF << SPI_CR1_DFF;
	//5.Configure the CPOL
	tempreg |= pSPIHandle->SPI_Config.SPI_CPOL << SPI_CR1_CPOL;
	//6.Configure the CPHA
	tempreg |= pSPIHandle->SPI_Config.SPI_CPHA << SPI_CR1_CPHA;
	//7.Configure the SSM

	tempreg |= pSPIHandle->SPI_Config.SSM << SPI_CR1_SSM;
	pSPIHandle->pSPIx->CR1 = tempreg;
}
void SPI_DeInit(SPI_RegDef_t *pSPIx) {
	//todo
	if (pSPIx == SPI1) {
		SPI1_REG_RESET();
	} else if (pSPIx == SPI2) {
		SPI2_REG_RESET();
	} else if (pSPIx == SPI3) {
		SPI3_REG_RESET();
	}
}

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName) {
	if (pSPIx->SR & FlagName) {
		return FLAG_SET;
	}
	pSPIx->SR |= FlagName;
	return FLAG_RESET;

}
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *TxBuffer, uint32_t Len) {
	while (Len > 0) {
		//1.Wait until TXE is set
		while (SPI_GetFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET)
			;

		//2.Check the DFF bit in CR1
		if ((pSPIx->CR1 & (1 << SPI_CR1_DFF))) {
			//16 bit DFF
			//1.Load the data in to the DR

			pSPIx->DR = *TxBuffer;
			Len--;
			Len--;
			*TxBuffer++;
		} else {
			//8 bit DF
			pSPIx->DR = *TxBuffer;
			Len--;
			*TxBuffer++;
		}
	}
}

void SPI_RecieveData(SPI_RegDef_t *pSPIx, uint8_t *RxBuffer, uint32_t Len) {
	while (Len > 0) {
		//1.Wait until TXE is set
		while (SPI_GetFlagStatus(pSPIx, SPI_RXNE_FLAG) == (uint8_t) FLAG_RESET)
			;

		//2.Check the DFF bit in CR1
		if ((pSPIx->CR1 & (1 << SPI_CR1_DFF))) {
			//16 bit DFF
			//1.Load the data from DR for RXbuffer

			*((uint16_t*) RxBuffer) = pSPIx->DR;
			Len--;
			Len--;
			(uint16_t*) RxBuffer++;
		} else {
			//8 bit DF
			RxBuffer = pSPIx->DR;
			Len--;
			*RxBuffer++;
		}
	}

}

uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len) {
	uint8_t state = pSPIx->TxState;
	//1.Save the Tx Buffer adress and Len information in some global variables
	pSPIx->pTxBuffer = pTxBuffer;
	pSPIx->TxLen = Len;
	//2.Mark the SPI state as busy in transmission so that
	//no other code can take over same SPI peripheral until transmission is over
	pSPIx->TxState = SPI_BUSY_IN_TX;
	//3.Enable the TXEIE control bit to get interrupt whenever TXE flag is set in SR
	pSPIx->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE);
	//4.Data Transmission will be handled by the ISR code
}
uint8_t SPI_RecieveDataIT(SPI_Handle_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len) {
	uint8_t state = pSPIx->RxState;
	//1.Save the Tx Buffer adress and Len information in some global variables
	pSPIx->pRxBuffer = pRxBuffer;
	pSPIx->RxLen = Len;
	//2.Mark the SPI state as busy in transmission so that
	//no other code can take over same SPI peripheral until transmission is over
	pSPIx->RxState = SPI_BUSY_IN_RX;
	//3.Enable the TXEIE control bit to get interrupt whenever TXE flag is set in SR
	pSPIx->pSPIx->CR2 |= (1 << SPI_CR2_RXNEIE);
	//4.Data Transmission will be handled by the ISR code

}

void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnOrDi) {
	if (EnOrDi == ENABLE) {
		pSPIx->CR1 |= (1 << SPI_CR1_SPE);
	} else {
		pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
	}
}

void SPI_SSIconfig(SPI_RegDef_t *pSPIx, uint8_t EnOrDi) {

	if (EnOrDi == ENABLE) {
		pSPIx->CR1 |= (1 << SPI_CR1_SSI);
	} else {
		pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
	}

}

void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnOrDi) {
	if (EnOrDi == ENABLE) {
		pSPIx->CR2 |= (1 << SPI_CR2_SSOE);
	} else {
		pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
	}
}

void SPI_IRQHandling(SPI_Handle_t *pHandle) {
	uint8_t temp1, temp2;
	//first lets check for TXE
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_TXE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_TXEIE);

	if (temp1 && temp2) {
		//handle TXE
		spi_txe_interrupt_handle(pHandle);
	}
	//check for RXNE
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_TXE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_SR_RXNE);

	if (temp1 && temp2) {
		//handle RXNE
		spi_rxne_interrupt_handle(pHandle);

	}

	//check for ovr flag
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_OVR);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);

	if (temp1 && temp2) {
		//handle ovr error

		spi_ovr_err_interrupt_handler(pHandle);
	}
}

//some helper function implementation

static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle) {
	//2.Check the DFF bit in CR1
	if ((pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))) {
		//16 bit DFF
		//1.Load the data from DR for RXbuffer
		pSPIHandle->pSPIx->DR = *((uint16_t*) pSPIHandle->pTxBuffer);
		pSPIHandle->TxLen--;
		pSPIHandle->TxLen--;
		(uint16_t*) pSPIHandle->pTxBuffer;
	} else {
		//8 bit DF
		pSPIHandle->pSPIx->DR = *pSPIHandle->pTxBuffer;
		pSPIHandle->TxLen--;
		pSPIHandle->pTxBuffer;
	}
	if (!pSPIHandle->TxLen) {
		//TxLen is zero are so close the spi transmission and inform the application that
		//Tx is over

		//This prevents interrupts from setting up of TXE flag
		SPI_CloseTransmission(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_TX_CMPLT);
	}
}
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle) {

	//check the DFF bit in CR1
	if ((pSPIHandle->pSPIx->CR1 && (1 << SPI_CR1_DFF))) {
		//16 bit DFF
		//1.load the data
		//16 bit DFF
		//1.Load the data from DR for RXbuffer
		*((uint16_t*) pSPIHandle->pRxBuffer) = (uint16_t) pSPIHandle->pSPIx->DR;
		pSPIHandle->RxLen -= 2;
		(uint16_t*) pSPIHandle->pRxBuffer--;
		(uint16_t*) pSPIHandle->pRxBuffer--;
	} else {
		//8 bit DF
		*(pSPIHandle->pRxBuffer) = (uint8_t) pSPIHandle->pSPIx->DR;
		pSPIHandle->RxLen--;
		pSPIHandle->pRxBuffer--;
	}
	if (!pSPIHandle->RxLen) {
		//TxLen is zero are so close the spi transmission and inform the application that
		//Tx is over

		//This prevents interrupts from setting up of TXE flag
		SPI_CloseReception(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_TX_CMPLT);
	}

}
static void spi_ovr_err_interrupt_handler(SPI_Handle_t *pSPIHandle) {

	uint8_t temp;
	//1.Clear the ovr flag
	if (pSPIHandle->TxState != SPI_BUSY_IN_TX) {
		temp = pSPIHandle->pSPIx->DR;
		temp = pSPIHandle->pSPIx->SR;

	}
	(void) temp;
	//2.Inform the application
	SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_OVR_ERR);

}

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle) {
	pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer = NULL;
	pSPIHandle->TxLen = 0;
	pSPIHandle->TxState = SPI_READY;
}

void SPI_CloseReception(SPI_Handle_t *pSPIHandle) {
	pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);
	pSPIHandle->pRxBuffer = NULL;
	pSPIHandle->RxLen = 0;
	pSPIHandle->RxState = SPI_READY;
}

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx) {
	uint8_t temp;
	temp = pSPIx->DR;
	temp = pSPIx->SR;
	(void) temp;
}
__weak void SPI_ApplicationEventCallback(SPI_Handle_t *pHandle, uint8_t AppEv) {

}

