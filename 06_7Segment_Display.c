/*
 * 8052 Microcontroller - 7-Segment Display Example
 * Displays numbers 0-9 on a common cathode 7-segment display
 * Display connected to Port 2
 */

#include <reg52.h>

// 7-segment display patterns for digits 0-9 (common cathode)
// Format: DP g f e d c b a
unsigned char seg_pattern[10] = {
    0x3F,  // 0: 00111111
    0x06,  // 1: 00000110
    0x5B,  // 2: 01011011
    0x4F,  // 3: 01001111
    0x66,  // 4: 01100110
    0x6D,  // 5: 01101101
    0x7D,  // 6: 01111101
    0x07,  // 7: 00000111
    0x7F,  // 8: 01111111
    0x6F   // 9: 01101111
};

// Simple delay function
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++) {
        for(j = 0; j < 1275; j++);
    }
}

void main(void) {
    unsigned char digit = 0;
    
    while(1) {
        // Display current digit
        P2 = seg_pattern[digit];
        
        // Wait 1 second
        delay_ms(1000);
        
        // Increment digit
        digit++;
        if(digit > 9) {
            digit = 0;  // Reset to 0 after 9
        }
    }
}

