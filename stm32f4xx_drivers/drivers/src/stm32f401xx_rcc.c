

#include "stm32fr01xx_rcc.h"

uint16_t AHB_PreScaler[8] = {2,4,8,16,64,128,256,512};
uint8_t APB1_PreScaler[4] = { 2, 4 , 8, 16};


uint32_t RCC_GetPCLK2Value(void){
	uint32_t SystemClock= 0 , tmp ,pclk2;
	uint8_t clk_src = (RCC->CFGR >> 2) & 0x3;
	uint8_t ahbp,apb1p;

	if(clk_src == 0){
		SystemClock = 160000000;
	}else{
		SystemClock = 80000000;
	}
	tmp = (RCC->CFGR >> 4 ) & 0xF;
	if(tmp < 0x08){
		ahbp =1;
	}else{
		ahbp = AHB_PreScaler[tmp-8];
	}
	//apb1
    tmp = ((RCC->CFGR >> 10 ) & 0x7);
	    if(tmp < 4)
		{
			apb1p = 1;
		}else
		{
			apb1p = APB1_PreScaler[tmp-4];
		}

		pclk2 =  (SystemClock / ahbp) /apb1p;

		return pclk2;
}


uint32_t RCC_GetPCLK1Value(void){
 uint32_t pclk1,SystemClock;
 uint8_t clksrc,temp,ahbp,apb1p;

 clksrc= ((RCC->CFGR >> 2)& 0x3);
 if(clksrc==0){
	 SystemClock=16000000;
 }else if(clksrc=1){
	 SystemClock=8000000;
 }else if(clksrc=2){
	 SystemClock = RCC_GetPLLOutputClock();
 }

 //for ahb
 temp = ((RCC->CFGR >> 4 )& 0xF);
}
