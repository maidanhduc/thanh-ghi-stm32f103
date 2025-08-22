#ifndef __EXTI_H
#define __EXTI_H

#include "TYPE.h"
#include "AFIO.h"
#include "GPIO.h"

#define NVIC_ISER0 *((uint32_t *)(0xE000E100))
#define NVIC_ISER1 *((uint32_t *)(0xE000E104))

#define EXTI_RISING_MODE 					0x00
#define EXTI_FALLING_MODE 				0x01
#define EXTI_BOTH_MODE 						0x02

typedef struct{
	__32BIT IMR;
	__32BIT EMR;
	__32BIT RTSR;
	__32BIT FTSR;
	__32BIT SWIER;
	__32BIT PR;
	
}EXTI_TypeDef;

#define EXTI ((volatile EXTI_TypeDef*)  0x40010400UL)

void EXTI0_Init(void);
void EXTI0_IRQHandler(void);
void EXTI_Init(uint16_t gpio_pin,volatile GPIO_Typedef* port, uint8_t mode);
uint8_t get_stt_pin(uint16_t gpio_pin); // su dung de xac dinh so tt pin 0-15;
#endif
