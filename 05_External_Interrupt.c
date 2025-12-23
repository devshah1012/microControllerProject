/*
 * 8052 Microcontroller - External Interrupt Example
 * Uses INT0 (P3.2) external interrupt to toggle LED
 * LED connected to P1.0
 */

#include <reg52.h>

// Define LED pin
sbit LED = P1^0;
sbit INT0_PIN = P3^2;

// External interrupt 0 service routine
void ext0_isr(void) interrupt 0 {
    LED = ~LED;  // Toggle LED on interrupt
}

void main(void) {
    // Initialize LED
    LED = 0;
    
    // Configure INT0 for falling edge trigger
    IT0 = 1;  // Set INT0 to edge-triggered mode
    
    // Enable external interrupt 0
    EX0 = 1;
    
    // Enable global interrupts
    EA = 1;
    
    // Main loop
    while(1) {
        // Other tasks can be performed here
        // LED toggling is handled by interrupt
    }
}

