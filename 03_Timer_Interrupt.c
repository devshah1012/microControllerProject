/*
 * 8052 Microcontroller - Timer Interrupt Example
 * Uses Timer 0 to generate periodic interrupts for LED blinking
 * LED connected to P1.0
 */

#include <reg52.h>

// Define LED pin
sbit LED = P1^0;

// Timer 0 interrupt service routine
void timer0_isr(void) interrupt 1 {
    static unsigned int counter = 0;
    
    // Reload timer for 50ms interrupt (12MHz crystal)
    TH0 = 0x3C;  // High byte
    TL0 = 0xB0;  // Low byte
    
    counter++;
    if(counter >= 10) { // 10 * 50ms = 500ms
        LED = ~LED;     // Toggle LED
        counter = 0;
    }
}

void main(void) {
    // Initialize LED
    LED = 0;
    
    // Configure Timer 0 in Mode 1 (16-bit timer)
    TMOD = 0x01;  // Timer 0, Mode 1
    
    // Set initial timer value for 50ms (12MHz crystal)
    TH0 = 0x3C;
    TL0 = 0xB0;
    
    // Enable Timer 0 interrupt
    ET0 = 1;
    
    // Enable global interrupts
    EA = 1;
    
    // Start Timer 0
    TR0 = 1;
    
    // Main loop - do other tasks here
    while(1) {
        // Other code can run here
        // LED blinking is handled by interrupt
    }
}

