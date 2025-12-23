# 8052 Microcontroller Source Code Examples

This repository contains sample source code examples for the 8052 microcontroller (8051 family variant).

## Examples Included

### 1. **01_LED_Blink.c**
   - Basic GPIO output example
   - Blinks an LED connected to P1.0
   - Demonstrates simple delay function

### 2. **02_Button_Input.c**
   - GPIO input example
   - Reads button state and toggles LED
   - Includes debouncing logic

### 3. **03_Timer_Interrupt.c**
   - Timer 0 interrupt example
   - Uses timer interrupt for periodic LED blinking
   - Demonstrates interrupt service routine

### 4. **04_UART_Serial.c**
   - Serial communication example
   - UART transmit and receive
   - Echo program that sends received characters back

### 5. **05_External_Interrupt.c**
   - External interrupt (INT0) example
   - Toggles LED on external interrupt trigger
   - Demonstrates edge-triggered interrupt

### 6. **06_7Segment_Display.c**
   - 7-segment display driver
   - Displays numbers 0-9
   - Includes segment pattern lookup table

### 7. **07_PWM_Generation.c**
   - PWM signal generation using Timer 0
   - Variable duty cycle control
   - Useful for motor speed control, LED dimming

### 8. **08_ADC_Reading.c**
   - External ADC interface example (ADC0804)
   - Reads analog values and displays on LEDs
   - Note: 8052 requires external ADC chip

### 9. **09_LCD_Display.c**
   - HD44780 LCD driver (16x2 display)
   - 4-bit interface mode
   - Text display functions

### 10. **10_Multi_Task_Timer.c**
   - Multiple timer usage example
   - Timer 0 for LED control
   - Timer 1 for UART baud rate generation

### 11. **11_Stepper_Motor_Driver.c**
   - Basic stepper motor control
   - Full step and half step modes
   - Direction and speed control via buttons
   - Wave drive and two-phase drive sequences

### 12. **12_Stepper_Motor_Timer.c**
   - Stepper motor control using Timer 0 interrupt
   - Precise timing for motor steps
   - Button-based direction and speed control
   - Non-blocking operation

### 13. **13_Stepper_Motor_Advanced.c**
   - Advanced stepper motor driver with position control
   - Speed ramping (acceleration/deceleration)
   - Multiple step modes (Wave, Full Step, Half Step)
   - Position tracking and absolute positioning
   - Move to specific position or relative steps

## Hardware Requirements

- 8052 microcontroller (or compatible 8051 family)
- Crystal oscillator (typically 11.0592MHz or 12MHz)
- Basic components: LEDs, resistors, buttons, etc.
- Optional: LCD display, 7-segment display, ADC chip, stepper motor, etc.

## Compilation

These examples are written for Keil C51 compiler or SDCC (Small Device C Compiler).

### Using Keil C51:
1. Create a new project
2. Add the source file
3. Configure for 8052 target
4. Build and download to microcontroller

### Using SDCC:
```bash
sdcc -mmcs51 --model-large filename.c
```

## Pin Connections

### Common Pin Assignments:
- **P1.0**: LED output (most examples)
- **P1.4-P1.7**: LCD data pins (4-bit mode)
- **P2**: 7-segment display or LED array
- **P3.0**: LCD RS pin
- **P3.1**: LCD EN pin
- **P3.2**: Button input / INT0
- **P3.0-P3.1**: UART (TXD, RXD)
- **P1.0-P1.3**: Stepper motor coils (examples 11-13)
- **P3.2-P3.3**: Control buttons for stepper motor

## Notes

- Delay functions are approximate and depend on crystal frequency
- Timer values are calculated for 12MHz or 11.0592MHz crystals
- Adjust timer reload values based on your crystal frequency
- Some examples require external components (ADC, LCD, etc.)
- All examples use standard 8051/8052 register definitions (reg52.h)

## License

These examples are provided as-is for educational purposes.

