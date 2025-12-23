/*
 * 8052 Microcontroller - LCD Display Example (16x2 LCD)
 * Displays text on HD44780 compatible LCD
 * LCD data pins connected to Port 1, control pins to Port 3
 */

#include <reg52.h>

// LCD control pins
sbit LCD_RS = P3^0;  // Register Select
sbit LCD_EN = P3^1;  // Enable
sbit LCD_D4 = P1^4;  // Data bit 4
sbit LCD_D5 = P1^5;  // Data bit 5
sbit LCD_D6 = P1^6;  // Data bit 6
sbit LCD_D7 = P1^7;  // Data bit 7

// Simple delay function
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++) {
        for(j = 0; j < 1275; j++);
    }
}

void delay_us(unsigned int us) {
    unsigned int i;
    for(i = 0; i < us; i++);
}

// Send 4-bit command/data to LCD
void lcd_send_nibble(unsigned char nibble) {
    LCD_D4 = (nibble & 0x01) ? 1 : 0;
    LCD_D5 = (nibble & 0x02) ? 1 : 0;
    LCD_D6 = (nibble & 0x04) ? 1 : 0;
    LCD_D7 = (nibble & 0x08) ? 1 : 0;
    
    LCD_EN = 1;
    delay_us(1);
    LCD_EN = 0;
    delay_us(1);
}

// Send command to LCD
void lcd_command(unsigned char cmd) {
    LCD_RS = 0;  // Command mode
    lcd_send_nibble(cmd >> 4);  // Send high nibble
    lcd_send_nibble(cmd & 0x0F); // Send low nibble
    delay_ms(2);
}

// Send data to LCD
void lcd_data(unsigned char dat) {
    LCD_RS = 1;  // Data mode
    lcd_send_nibble(dat >> 4);  // Send high nibble
    lcd_send_nibble(dat & 0x0F); // Send low nibble
    delay_ms(1);
}

// Initialize LCD
void lcd_init(void) {
    delay_ms(50);  // Wait for LCD to power up
    
    // Initialize 4-bit mode
    LCD_RS = 0;
    lcd_send_nibble(0x03);
    delay_ms(5);
    lcd_send_nibble(0x03);
    delay_ms(1);
    lcd_send_nibble(0x03);
    delay_ms(1);
    lcd_send_nibble(0x02);  // Set to 4-bit mode
    delay_ms(1);
    
    // Function set: 4-bit mode, 2 lines, 5x7 font
    lcd_command(0x28);
    
    // Display control: display on, cursor off, blink off
    lcd_command(0x0C);
    
    // Clear display
    lcd_command(0x01);
    delay_ms(2);
    
    // Entry mode set: increment cursor, no shift
    lcd_command(0x06);
}

// Set cursor position
void lcd_gotoxy(unsigned char x, unsigned char y) {
    unsigned char address;
    if(y == 0) {
        address = 0x80 + x;  // First line
    } else {
        address = 0xC0 + x;  // Second line
    }
    lcd_command(address);
}

// Print string on LCD
void lcd_print(unsigned char *str) {
    while(*str) {
        lcd_data(*str++);
    }
}

void main(void) {
    // Initialize LCD
    lcd_init();
    
    // Display message on first line
    lcd_gotoxy(0, 0);
    lcd_print("8052 LCD Example");
    
    // Display message on second line
    lcd_gotoxy(0, 1);
    lcd_print("Hello World!");
    
    while(1) {
        // Main loop - can update display here
    }
}

