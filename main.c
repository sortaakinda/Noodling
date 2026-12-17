#include <stdio.h>
#include <stdint.h>
#include "global.h"
#include "stm32f446xx.h"

volatile unsigned char led_on = 0;

int main(void) {
    // Enable clock for GPIO A, GPIO C
    RCC->AHB1ENR |= (RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN);
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    // Set port A LED pin, mode: OUTPUT
    GPIOA->MODER &= ~(3U << (LED_PIN)*2);
    GPIOA->MODER |= (0x01 << (LED_PIN)*2);
    GPIOA->OTYPER &= ~(1U << LED_PIN);

    // Configure rotary encoder OUTPUT B to PA0 input: pull-up
    GPIOA->MODER &= ~(3U << (ROTARY_A_PIN)*2);  // Set PA0 as input
    GPIOA->PUPDR &= ~(3U << (ROTARY_A_PIN)*2);  // Clear pin config
    GPIOA->PUPDR |= (1U << (ROTARY_A_PIN)*2);  // config pull-up 

    // MAP EXTI line to PA0
    SYSCFG->EXTICR[0] &= ~SYSCFG_EXTICR1_EXTI0_Msk; // is this clearing the first 4 bits?
    SYSCFG->EXTICR[0] |=  SYSCFG_EXTICR1_EXTI0_PA;  // set the first 4 bits to 0000 for PA0

    // Config PA0 interrupt on falling edge
    EXTI->IMR |= (1 << ROTARY_A_PIN);  // unmask EXTI line
    // Configure interrupt to trigger on falling edge
    EXTI->FTSR |= (1 << ROTARY_A_PIN);  // falling edge trigger

    // Set port C mode, INPUT
    GPIOC->MODER &= ~(0x03 << (BUTTON_PIN)*2);
    GPIOC->PUPDR &= ~(0x03 << (BUTTON_PIN)*2);
    GPIOC->PUPDR |= (1U << (BUTTON_PIN * 2));

    // MAP EXTI line to PC13s
    SYSCFG->EXTICR[3] &= ~SYSCFG_EXTICR4_EXTI13_Msk;
    SYSCFG->EXTICR[3] |=  SYSCFG_EXTICR4_EXTI13_PC;

    // Setup what kind of input event will trigger the EXTI line 
    // Enable interrupt for button pin
    EXTI->IMR |= (1 << BUTTON_PIN);  // unmask EXTI line
    // Configure interrupt to trigger on rising edge
    EXTI->RTSR &= ~(1 << BUTTON_PIN);  // rising edge trigger    
    // Configure interrupt to trigger on falling edge
    EXTI->FTSR |= (1 << BUTTON_PIN);  // falling edge trigger
    
    // Enable NVIC interrupt for EXTI1 at minimum priority
    NVIC_SetPriority(EXTI15_10_IRQn, 0x03);
    NVIC_EnableIRQ(EXTI15_10_IRQn);

    // Enable NVIC interrupt for EXTI4 at minimum priority
    NVIC_SetPriority(EXTI0_IRQn, 0x03);
    NVIC_EnableIRQ(EXTI0_IRQn);

    while (1) {
        if (led_on)
            GPIOA->BSRR = (1U << LED_PIN);
        else
            GPIOA->BSRR = (1U << (LED_PIN + 16U));
    }
}