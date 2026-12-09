#include <stdio.h>
#include <stdint.h>
#include "global.h"
#include "stm32f446xx.h"

volatile unsigned char led_on = 0;

int main(void) {
    // Enable GPIO A, GPIO C
    RCC->AHB1ENR |= (RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN);
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    // Set port A mode, OUTPUT
    GPIOA->MODER &= ~(0x03 << (LED_PIN)*2);
    GPIOA->MODER |= (0x01 << (LED_PIN)*2);
    GPIOA->OTYPER &= ~(1U << LED_PIN);

    // Set port C mode, INPUT
    GPIOC->MODER &= ~(0x03 << (BUTTON_PIN)*2);
    GPIOC->PUPDR &= ~(0x03 << (BUTTON_PIN)*2);
    GPIOC->PUPDR |= (1U << (BUTTON_PIN * 2));

    // MAP EXTI line to PC13
    SYSCFG->EXTICR[3] &= ~SYSCFG_EXTICR4_EXTI13_Msk;
    SYSCFG->EXTICR[3] |=  SYSCFG_EXTICR4_EXTI13_PC;

    // Setup what kind of input event will trigger the EXTI line 
    // Enable interrupt for button pin
    EXTI->IMR |= (1 << BUTTON_PIN);  // unmask EXTI line
    // Configure interrupt to trigger on rising edge
    EXTI->RTSR &= ~(1 << BUTTON_PIN);  // rising edge trigger    
    // Configure interrupt to trigger on falling edge
    EXTI->FTSR |= (1 << BUTTON_PIN);  // falling edge trigger
    
    // Enable NVIC interrupt for EXTI at minimum priority
    NVIC_SetPriority(EXTI15_10_IRQn, 0x03);
    NVIC_EnableIRQ(EXTI15_10_IRQn);

    while (1) {;;}
}