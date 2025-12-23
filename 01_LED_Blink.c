/*
 * 8052 Microcontroller - LED Blink Example
 * This example demonstrates basic GPIO output to blink an LED
 * connected to P1.0
 */

#include <reg52.h>

// Define LED pin
sbit LED = P1^0;

// Simple delay function
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++) {
        for(j = 0; j < 1275; j++); // Approximate 1ms delay at 12MHz
    }
}

void main(void) {
    // Initialize LED pin as output
    LED = 0;
    
    while(1) {
        LED = 1;        // Turn LED ON
        delay_ms(500);  // Wait 500ms
        LED = 0;        // Turn LED OFF
        delay_ms(500);  // Wait 500ms
    }
}

