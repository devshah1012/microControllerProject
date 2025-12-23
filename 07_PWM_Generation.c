/*
 * 8052 Microcontroller - PWM Generation Example
 * Generates PWM signal on P1.0 using Timer 0
 * Duty cycle can be adjusted
 */

#include <reg52.h>

// Define PWM output pin
sbit PWM_OUT = P1^0;

// PWM variables
unsigned char pwm_duty = 50;  // Duty cycle (0-100)
unsigned char pwm_counter = 0;

// Timer 0 interrupt service routine for PWM
void timer0_isr(void) interrupt 1 {
    // Reload timer for high frequency PWM (10kHz at 12MHz)
    TH0 = 0xFF;
    TL0 = 0xCE;
    
    pwm_counter++;
    
    if(pwm_counter >= 100) {
        pwm_counter = 0;
    }
    
    // Generate PWM signal
    if(pwm_counter < pwm_duty) {
        PWM_OUT = 1;  // High
    } else {
        PWM_OUT = 0;  // Low
    }
}

void main(void) {
    // Initialize PWM output
    PWM_OUT = 0;
    
    // Configure Timer 0 in Mode 2 (8-bit auto-reload)
    TMOD = 0x02;
    
    // Set timer reload value for 10kHz PWM (12MHz crystal)
    TH0 = 0xFF;
    TL0 = 0xCE;
    
    // Enable Timer 0 interrupt
    ET0 = 1;
    
    // Enable global interrupts
    EA = 1;
    
    // Start Timer 0
    TR0 = 1;
    
    // Main loop - can adjust duty cycle here
    while(1) {
        // Example: Gradually increase duty cycle
        delay_ms(100);
        pwm_duty++;
        if(pwm_duty > 100) {
            pwm_duty = 0;
        }
    }
}

// Simple delay function
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++) {
        for(j = 0; j < 1275; j++);
    }
}

