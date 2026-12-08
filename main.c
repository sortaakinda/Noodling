#include <stdio.h>
#include <stdint.h>
#include "stm32f446xx.h"

#define BUTTON_PIN (13)  // PC13
#define LED_PIN    (5)  // PA5

volatile unsigned char led_on;  // LED state tracker

int main(void) {
    /*
    */
    // Enable GPIO A, GPIO C
    RCC->AHB1ENR |= (RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN);
    // Set port A mode, OUTPUT
    GPIOA->MODER &= ~(0x03 << (LED_PIN)*2);
    GPIOA->MODER |= (0x01 << (LED_PIN)*2);
    GPIOA->OTYPER &= ~(0x03 << (LED_PIN)*2);

    // Set port C mode, INPUT
    GPIOC->MODER &= ~(0x03 << (BUTTON_PIN)*2);
    GPIOC->PUPDR &= ~(0x03 << (BUTTON_PIN)*2);
    GPIOC->PUPDR |= (1 << BUTTON_PIN);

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
    NVIC_SetPriority(EXTI4_15_IRQn, 0x03);
    NVIC_EnableIRQ(EXTI4_15_IRQn);

    // button state tracker
    uint8_t btn_down = 0;
    while (1) {
        uint32_t idr_val = ~GPIOC->IDR;
        if (idr_val & (1 << BUTTON_PIN)) {
            if (!btn_down) {
                GPIOA->ODR ^= (1 << LED_PIN);
            }
            btn_down = 1;
        }
        else
            btn_down = 0;
    }
}