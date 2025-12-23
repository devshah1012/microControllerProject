/*
 * 8052 Microcontroller - UART Serial Communication Example
 * Sends "Hello World" message and echoes received characters
 * Baud rate: 9600 (assuming 11.0592MHz crystal)
 */

#include <reg52.h>

// Function to initialize UART
void uart_init(void) {
    // Configure Timer 1 for UART baud rate generation
    TMOD |= 0x20;  // Timer 1, Mode 2 (8-bit auto-reload)
    
    // Set baud rate to 9600 (11.0592MHz crystal)
    TH1 = 0xFD;
    TL1 = 0xFD;
    
    // Start Timer 1
    TR1 = 1;
    
    // Configure Serial Control register
    SCON = 0x50;  // Mode 1, 8-bit UART, enable receiver
    
    // Enable UART interrupt (optional)
    // ES = 1;
    // EA = 1;
}

// Function to send a character via UART
void uart_send_char(unsigned char c) {
    SBUF = c;           // Load data into buffer
    while(!TI);         // Wait for transmission complete
    TI = 0;             // Clear transmit interrupt flag
}

// Function to send a string via UART
void uart_send_string(unsigned char *str) {
    while(*str) {
        uart_send_char(*str++);
    }
}

// Function to receive a character via UART
unsigned char uart_receive_char(void) {
    while(!RI);         // Wait for reception complete
    RI = 0;             // Clear receive interrupt flag
    return SBUF;        // Return received data
}

void main(void) {
    unsigned char received_char;
    
    // Initialize UART
    uart_init();
    
    // Send initial message
    uart_send_string("8052 UART Example\r\n");
    uart_send_string("Type a character to echo it back\r\n");
    
    while(1) {
        // Check if data is received
        if(RI) {
            received_char = uart_receive_char();
            uart_send_char('E');
            uart_send_char('c');
            uart_send_char('h');
            uart_send_char('o');
            uart_send_char(':');
            uart_send_char(' ');
            uart_send_char(received_char);
            uart_send_char('\r');
            uart_send_char('\n');
        }
    }
}

