#include <nvic.h>
#include "main.h"

void EXTI15_10_IRQHandler(void) {
    // Check if the interrupt was triggered by the button pin
    if (EXTI->PR & (1U << BUTTON_PIN)) {
        // Clear the pending interrupt flag
        EXTI->PR = (1U << BUTTON_PIN);
        
        // Toggle the LED state
        led_on = !led_on;

        if (led_on)
            GPIOA->BSRR = (1U << LED_PIN);
        else
            GPIOA->BSRR = (1U << (LED_PIN + 16U));
    }
}