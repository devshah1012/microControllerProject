/*
 * 8052 Microcontroller - ADC Reading Example
 * Reads analog value from external ADC (e.g., ADC0804)
 * ADC data connected to Port 1, control signals to Port 3
 * Note: 8052 doesn't have built-in ADC, requires external ADC chip
 */

#include <reg52.h>

// ADC control pins (example for ADC0804)
sbit ADC_CS = P3^0;    // Chip Select
sbit ADC_RD = P3^1;    // Read
sbit ADC_WR = P3^2;    // Write
sbit ADC_INTR = P3^3;  // Interrupt (End of Conversion)

// ADC data port
#define ADC_DATA_PORT P1

// Simple delay function
void delay_us(unsigned int us) {
    unsigned int i;
    for(i = 0; i < us; i++);
}

// Read ADC value
unsigned char read_adc(void) {
    unsigned char adc_value;
    
    // Start conversion
    ADC_CS = 0;      // Select ADC
    ADC_WR = 0;      // Start conversion
    delay_us(1);
    ADC_WR = 1;      // End start pulse
    
    // Wait for conversion to complete
    while(ADC_INTR == 1);  // Wait for low (conversion complete)
    
    // Read converted value
    ADC_RD = 0;      // Enable read
    delay_us(1);
    adc_value = ADC_DATA_PORT;  // Read data
    ADC_RD = 1;      // Disable read
    ADC_CS = 1;      // Deselect ADC
    
    return adc_value;
}

void main(void) {
    unsigned char adc_result;
    
    // Initialize ADC control pins
    ADC_CS = 1;
    ADC_RD = 1;
    ADC_WR = 1;
    
    while(1) {
        // Read ADC value
        adc_result = read_adc();
        
        // Use the ADC value (e.g., display on LEDs)
        P2 = adc_result;  // Display on Port 2 LEDs
        
        // Small delay before next reading
        delay_us(1000);
    }
}

