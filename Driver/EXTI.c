#include "EXTI.h"

void EXTI0_Init(void){
	AFIO->EXTICR1.REG &= ~(uint32_t)(0xF << 0);  //  xóa (clear) 4 bit EXTI0, giu nguyên các bit khác.
	EXTI->IMR.BITS.BIT0 = 1;
	EXTI->RTSR.BITS.BIT0 = 1;
	EXTI->FTSR.BITS.BIT0 = 0;
	
	NVIC_ISER0 |= (1<<6);  // set bit thu 6 len 1
}
void EXTI0_IRQHandler(void){
		if(EXTI->PR.BITS.BIT0){
			// doing sth
			EXTI->PR.REG |= (uint32_t)(1 << 0); // tat co bang cach set len 1
		}
}
uint8_t get_stt_pin(uint16_t gpio_pin){
	for (int i =0; i < 16;i++){
		if(gpio_pin & (1 << i )){
			return i;
		}
	}
	return 0xFF;
}
void EXTI_Init(uint16_t gpio_pin,volatile GPIO_Typedef* port, uint8_t mode){
	uint8_t port_code;
	uint8_t pin = get_stt_pin(gpio_pin); // thu tu cua bit
	// pin 0 - 15
	if(port == GPIOA){
		port_code = 0;
	}else if(port == GPIOB){
		port_code = 1;
	}else if(port == GPIOC){
		port_code = 2;
	} // 13 -> 4								0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 
	uint32_t shift = (( pin % 4 ) *4);  // 0 1 2 3 // 0 4 8 12 
	if(shift < 4){   // line 0,1,2,3
		AFIO->EXTICR1.REG &= (uint32_t)~(0xF << shift);
		AFIO->EXTICR1.REG |= (uint32_t)(port_code << shift);
	}else if(shift < 8){	// line 4,5,6,7
		AFIO->EXTICR2.REG &= (uint32_t)~(0xF << shift);
		AFIO->EXTICR2.REG |= (uint32_t)(port_code << shift);
	}else if(shift <12){	// ...
		AFIO->EXTICR3.REG &= (uint32_t)~(0xF << shift);
		AFIO->EXTICR3.REG |= (uint32_t)(port_code << shift);
	}else{
		AFIO->EXTICR4.REG &= (uint32_t)~(0xF << shift);
		AFIO->EXTICR4.REG |= (uint32_t)(port_code << shift);
	}
		EXTI->IMR.REG |= (5 << pin);
	if (mode == EXTI_RISING_MODE){
		EXTI->RTSR.REG |= (1 << pin);
		EXTI->FTSR.REG &= ~(1 << pin);
	}else if(mode == EXTI_FALLING_MODE){
		EXTI->RTSR.REG &= ~(1 << pin);
		EXTI->FTSR.REG |= (1 << pin);
	}else if(mode == EXTI_BOTH_MODE){
		EXTI->RTSR.REG |= (1 << pin);
		EXTI->FTSR.REG |= (1 << pin);
	}else{
		
	}
	if (pin <= 4){
		NVIC_ISER0 |= ( 1<< (6 + pin));
	}else if(pin <=9){
		NVIC_ISER0 |= (1 << 23);
	}else{
		NVIC_ISER1 |= (1<< (40-32));
	}
	
}


