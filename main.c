#include <stdio.h>
#include <stdint.h>
#include "stm32f446xx.h"

#define BUTTON_PIN (13)  // PC13
#define LED_PIN    (5)  // PA5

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