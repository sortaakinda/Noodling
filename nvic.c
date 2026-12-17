#include <nvic.h>
#include "main.h"

void EXTI15_10_IRQHandler(void) {
    // Check if the interrupt was triggered by the button pin
    if (EXTI->PR & (1U << BUTTON_PIN)) {
        // Clear the pending interrupt flag
        EXTI->PR = (1U << BUTTON_PIN);
        
        // Toggle the LED state
        led_on = !led_on;
    }
}

void EXTI0_IRQHandler(void) {
    // Check if the interrupt was triggered by the rotary encoder pin
    if (EXTI->PR & (1U << ROTARY_A_PIN)) {
        // Clear the pending interrupt flag
        EXTI->PR = (1U << ROTARY_A_PIN);
        
        // Toggle the LED state
        led_on = !led_on;
    }
}