/*
 * 8052 Microcontroller - Button Input Example
 * This example reads a button input and toggles an LED
 * Button connected to P3.2 (INT0), LED connected to P1.0
 */

#include <reg52.h>

// Define pins
sbit LED = P1^0;
sbit BUTTON = P3^2;

// Simple delay function
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++) {
        for(j = 0; j < 1275; j++);
    }
}

void main(void) {
    unsigned char buttonState = 0;
    unsigned char lastButtonState = 1;
    
    // Initialize
    LED = 0;
    BUTTON = 1; // Enable internal pull-up
    
    while(1) {
        buttonState = BUTTON;
        
        // Detect button press (falling edge)
        if((buttonState == 0) && (lastButtonState == 1)) {
            delay_ms(50); // Debounce delay
            if(BUTTON == 0) {
                LED = ~LED; // Toggle LED
            }
        }
        
        lastButtonState = buttonState;
        delay_ms(10); // Small delay for debouncing
    }
}

