#include "main.h"

int main(void)
{
	
	RCC->AHB1ENR = RCC_AHB1ENR_GPIOEEN;
	
	// led
	GPIOE->MODER &= ~(3 << (13 * 2)); // clear registr
	GPIOE->MODER |= (1 << (13 * 2)); // output pin
	
	GPIOE->OTYPER &= ~(1 << 13); // clear and install default 0 - push-pull
	
	GPIOE->OSPEEDR &= ~(3 << (13 * 2)); // clear registr
	GPIOE->OSPEEDR |= (2 << (13 * 2)); // pin high speed 
	
	// sw1
	GPIOE->MODER &= ~(3 << (10 * 2)); // clear and install input mode - 0
	GPIOE->PUPDR &= ~(3 << (10 * 2)); // clear registr and nopull mode

  while (1)
  {
		if(!(GPIOE->IDR & (1 << 10)))
			GPIOE->ODR &= ~(1 << 13); // led1_on
		else
			GPIOE->ODR |= (1 << 13); // led1_off
  }
}