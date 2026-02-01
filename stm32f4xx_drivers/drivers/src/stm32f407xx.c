#include "stm32fr01xx.h"
/*********************************************************************
 * @fn      		  - GPIO_PeriClockControl
 *
 * @brief             - This function enables or disables peripheral clock for the given GPIO port
 *
 * @param[in]         - base address of the gpio peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none
 */

// Peripheral Clock
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnOrDi) {
	if (EnOrDi == ENABLE) {
		if (pGPIOx == GPIOA) {
			GPIOA_PCLK_EN();
		} else if (pGPIOx == GPIOB) {
			GPIOB_PCLK_EN();
		} else if (pGPIOx == GPIOC) {
			GPIOC_PCLK_EN();
		} else if (pGPIOx == GPIOD) {
			GPIOD_PCLK_EN();
		} else if (pGPIOx == GPIOE) {
			GPIOE_PCLK_EN();
		} else if (pGPIOx == GPIOH) {
			GPIOH_PCLK_EN();
		}
	} else {

	}

}

/*********************************************************************
 * @fn      		  - GPIO_Initialization
 *
 * @brief             - This function Initialization and the put the data
 *
 * @param[in]         - base address of the gpio peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none
 */

//GPIO_DeInit and Init
void GPIO_Init(GPIO_Handle_t *pGPIOHandle) {

	uint32_t temp = 0; // Temporary register

	//Enable the clock
	GPIO_PeriClockControl(pGPIOHandle->pGPIOx, ENABLE);

	//1.Configure the mode of the gpio pin
	if (pGPIOHandle->GPIO_PinConfg.GPIO_Mode <= GPIO_MODE_ANALOG) {
		temp = (pGPIOHandle->GPIO_PinConfg.GPIO_Mode << (2 * pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER &= ~(0x3 << (2 * pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER |= temp;
	} else {
		if (pGPIOHandle->GPIO_PinConfg.GPIO_Mode == GPIO_MODE_IT_FT) {
			//1.configure the FTSR
			EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber);
			EXTI->RTSR &= ~(1 << pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber);
		} else if (pGPIOHandle->GPIO_PinConfg.GPIO_Mode == GPIO_MODE_IT_RT) {
			//1.configure the RTSR
			EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber);
			EXTI->FTSR &= ~(1 << pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber);
		} else if (pGPIOHandle->GPIO_PinConfg.GPIO_Mode == GPIO_MODE_IT_RFT) {
			//Configure both the FTSR and RTSR
			EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber);
			EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber);
		}
		//2.Configure the GPIO port selection in SYSCFG_EXTICR
		uint8_t temp1 = pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber / 4;
		uint8_t temp2 = pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber % 4;
		uint8_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);
		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[temp1] = portcode << (temp2 * 4);

		//3.Enable the exti interrupt delivery
		EXTI->IMR |= 1 << pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber;
	}

	//2.Configure the speed
	temp = (pGPIOHandle->GPIO_PinConfg.GPIO_Speed
			<< (2 * pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3
			<< (2 * pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR |= temp;

	//3.Configure the pupd Settings
	temp = (pGPIOHandle->GPIO_PinConfg.GPIO_Pull_up_down
			<< (2 * pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3
			<< (2 * pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR |= temp;

	//4.Configure the optype
	temp = (pGPIOHandle->GPIO_PinConfg.GPIO_Outtype
			<< pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER &= ~(0x1
			<< pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber); //clearing
	pGPIOHandle->pGPIOx->OTYPER |= temp;

	//5.Configure the alt functionality
	if (pGPIOHandle->GPIO_PinConfg.GPIO_Mode == GPIO_MODE_ALTFN) {
		uint8_t temp1, temp2;
		temp1 = pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber / 8;
		temp2 = pGPIOHandle->GPIO_PinConfg.GPIO_PinNumber % 8;
		pGPIOHandle->pGPIOx->AFR[temp1] &= ~(0xF << (4 * temp2)); //Clearing
		pGPIOHandle->pGPIOx->AFR[temp1] |=
				(pGPIOHandle->GPIO_PinConfg.GPIO_Alt_fun << (4 * temp2)); //Initializing
	}
}
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx) {
	if (pGPIOx == GPIOA) {
		GPIOA_REG_RESET();
	} else if (pGPIOx == GPIOB) {
		GPIOB_REG_RESET();
	} else if (pGPIOx == GPIOC) {
		GPIOC_REG_RESET();
	} else if (pGPIOx == GPIOD) {
		GPIOD_REG_RESET();
	} else if (pGPIOx == GPIOE) {
		GPIOE_REG_RESET();
	} else if (pGPIOx == GPIOH) {
		GPIOH_REG_RESET();
	} else {

	}

}

//WriteandRead From Input
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber) {
	uint8_t value;
	value = (uint8_t) ((pGPIOx->IDR >> PinNumber) & 0x00000001);
	return value;
}
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx) {
	uint16_t value;
	value = (uint16_t) pGPIOx->IDR;
	return value;
}
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber,
		uint8_t Value) {
	if (Value == GPIO_PIN_SET) {
		pGPIOx->ODR |= (1 << PinNumber);
	} else {
		pGPIOx->ODR &= ~(1 << PinNumber);
	}

}
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value) {
	pGPIOx->ODR = Value;

}
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber) {
	pGPIOx->ODR ^= (1 << PinNumber);
}

//IRQ_Handling
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnOrDi) {
	if (EnOrDi == ENABLE) {
		if (IRQNumber <= 31) {
			//Program ISER0 register
			*NVIC_ISER0 |= (1 << IRQNumber);
		} else if (IRQNumber > 31 && IRQNumber < 64) {
			//Program ISER1 Register
			*NVIC_ISER1 |= (1 << (IRQNumber % 32));
		} else if (IRQNumber >= 64 && IRQNumber < 96) {
			//Program ISER2 Register //64 to 95
			*NVIC_ISER2 |= (1 << (IRQNumber % 64));
		}
	} else {

		if (IRQNumber <= 31) {
			//Program ICER0 register
			*NVIC_ICER0 |= (1 << IRQNumber);
		} else if (IRQNumber > 31 && IRQNumber < 64) {
			//Program ICER1 Register
			*NVIC_ICER1 |= (1 << (IRQNumber % 32));
		} else if (IRQNumber >= 64 && IRQNumber < 96) {
			//Program ICER2 register
			*NVIC_ICER2 |= (1 << (IRQNumber % 64));
		}
	}

}
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority) {
	//1.first lets find out the ipr register
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;

	uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);
	*( NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}
void GPIO_IRQHandling(uint8_t PinNumber) {

	//Clear the Exti pr register corresponding to the pin number
	if (EXTI->PR & (1 << PinNumber)) {
		// Clear the pending register bit
		EXTI->PR |= (1 << PinNumber);
	}
}
