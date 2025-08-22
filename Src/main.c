#include <stdio.h>
#include <stdint.h>
#include "RCC.h"
#include "GPIO.h"
#include "EXTI.h"



uint8_t bit;
int main(){
	RCC_Enable_PortB();
	RCC_Enable_AFIO();
	RCC_Enable_PortA();
	//GPIO_Config(GPIOA, GPIO_PIN_0, GPIO_MODE_INPUT_PU);
	//GPIO_Config(GPIOB, GPIO_PIN_2, GPIO_MODE_OUTPUT_PP);
	GPIO_Config(GPIOB, GPIO_PIN_0, GPIO_MODE_INPUT_PD);
	EXTI_Init(GPIO_PIN_0,GPIOB,EXTI_RISING_MODE);
	
	while(1){
		bit = GPIOA->IDR.BITS.IDR0;
		
	}
}
