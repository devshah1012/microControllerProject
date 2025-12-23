/*
 * 8052 Microcontroller - Multi-Task Timer Example
 * Uses Timer 0 and Timer 1 for different tasks
 * Timer 0: LED blinking
 * Timer 1: UART baud rate generation
 */

#include <reg52.h>

// Define LED pin
sbit LED = P1^0;

// Timer variables
unsigned int timer0_counter = 0;
unsigned char led_state = 0;

// Timer 0 interrupt service routine (for LED)
void timer0_isr(void) interrupt 1 {
    // Reload timer for 10ms interrupt (12MHz crystal)
    TH0 = 0xD8;
    TL0 = 0xF0;
    
    timer0_counter++;
    
    // Toggle LED every 500ms (50 * 10ms)
    if(timer0_counter >= 50) {
        timer0_counter = 0;
        led_state = ~led_state;
        LED = led_state;
    }
}

// Initialize Timer 0
void timer0_init(void) {
    // Configure Timer 0 in Mode 1 (16-bit)
    TMOD |= 0x01;
    
    // Set initial value for 10ms (12MHz crystal)
    TH0 = 0xD8;
    TL0 = 0xF0;
    
    // Enable Timer 0 interrupt
    ET0 = 1;
    
    // Start Timer 0
    TR0 = 1;
}

// Initialize Timer 1 for UART
void timer1_init(void) {
    // Configure Timer 1 in Mode 2 (8-bit auto-reload)
    TMOD |= 0x20;
    
    // Set baud rate to 9600 (11.0592MHz crystal)
    TH1 = 0xFD;
    TL1 = 0xFD;
    
    // Start Timer 1
    TR1 = 1;
}

// Initialize UART
void uart_init(void) {
    timer1_init();
    SCON = 0x50;  // Mode 1, 8-bit UART, enable receiver
}

// Send character via UART
void uart_send_char(unsigned char c) {
    SBUF = c;
    while(!TI);
    TI = 0;
}

// Send string via UART
void uart_send_string(unsigned char *str) {
    while(*str) {
        uart_send_char(*str++);
    }
}

void main(void) {
    unsigned int counter = 0;
    
    // Initialize
    LED = 0;
    
    // Initialize timers
    timer0_init();
    uart_init();
    
    // Enable global interrupts
    EA = 1;
    
    // Send initial message
    uart_send_string("8052 Multi-Task Example\r\n");
    uart_send_string("Timer 0: LED Blink\r\n");
    uart_send_string("Timer 1: UART Baud Rate\r\n");
    
    // Main loop
    while(1) {
        counter++;
        
        // Send status message every 5 seconds (approximate)
        if(counter >= 500000) {
            counter = 0;
            uart_send_string("System Running...\r\n");
        }
    }
}

