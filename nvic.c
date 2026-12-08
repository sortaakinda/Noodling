#include <nvic.h>
#include "main.c"

void EXTI4_IRQHandler(void) {
    // Check if the interrupt was triggered by the button pin
    if(EXTI->PR && (1 << BUTTON_PIN)) {
        // Clear the pending interrupt flag
        EXTI->PR |= (1 << BUTTON_PIN);  
        // Toggle the LED state
        led_on = !led_on;
    }
}