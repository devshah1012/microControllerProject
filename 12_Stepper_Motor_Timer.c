/*
 * 8052 Microcontroller - Stepper Motor Driver with Timer Control
 * Uses Timer 0 interrupt for precise step timing
 * Motor coils connected to Port 1 (P1.0 - P1.3)
 * Direction control via button on P3.2
 * Speed control via button on P3.3
 */

#include <reg52.h>

// Stepper motor control pins (4 coils)
sbit COIL1 = P1^0;  // Coil A+
sbit COIL2 = P1^1;  // Coil A-
sbit COIL3 = P1^2;  // Coil B+
sbit COIL4 = P1^3;  // Coil B-

// Control buttons
sbit DIR_BUTTON = P3^2;  // Direction toggle button
sbit SPEED_BUTTON = P3^3; // Speed control button

// Motor control variables
unsigned char motor_direction = 0;  // 0 = clockwise, 1 = counter-clockwise
unsigned char step_mode = 0;         // 0 = full step, 1 = half step
unsigned char current_step = 0;      // Current step position
unsigned char motor_enable = 1;      // Motor enable flag
unsigned int step_counter = 0;       // Step counter for timing

// Speed levels (timer reload values for different speeds)
// Lower values = faster speed
unsigned char speed_level = 3;  // 0=fastest, 3=slowest
unsigned char speed_reload[4] = {0xF0, 0xE0, 0xC0, 0x80};

// Full step sequence (4 steps) - Wave Drive
unsigned char full_step_wave[4] = {
    0x09,  // 1001 - Coil1 and Coil4 ON
    0x03,  // 0011 - Coil1 and Coil2 ON
    0x06,  // 0110 - Coil2 and Coil3 ON
    0x0C   // 1100 - Coil3 and Coil4 ON
};

// Half step sequence (8 steps)
unsigned char half_step[8] = {
    0x09,  // 1001 - Step 1
    0x0B,  // 1011 - Step 2
    0x03,  // 0011 - Step 3
    0x07,  // 0111 - Step 4
    0x06,  // 0110 - Step 5
    0x0E,  // 1110 - Step 6
    0x0C,  // 1100 - Step 7
    0x0D   // 1101 - Step 8
};

// Set motor coils based on step pattern
void set_motor_coils(unsigned char pattern) {
    COIL1 = (pattern & 0x01) ? 1 : 0;  // Bit 0
    COIL2 = (pattern & 0x02) ? 1 : 0;  // Bit 1
    COIL3 = (pattern & 0x04) ? 1 : 0;  // Bit 2
    COIL4 = (pattern & 0x08) ? 1 : 0;  // Bit 3
}

// Move motor one step forward (clockwise)
void step_forward(void) {
    if(step_mode == 0) {
        // Full step mode
        set_motor_coils(full_step_wave[current_step]);
        current_step++;
        if(current_step >= 4) {
            current_step = 0;
        }
    } else {
        // Half step mode
        set_motor_coils(half_step[current_step]);
        current_step++;
        if(current_step >= 8) {
            current_step = 0;
        }
    }
}

// Move motor one step backward (counter-clockwise)
void step_backward(void) {
    if(step_mode == 0) {
        // Full step mode
        current_step--;
        if(current_step < 0) {
            current_step = 3;
        }
        set_motor_coils(full_step_wave[current_step]);
    } else {
        // Half step mode
        current_step--;
        if(current_step < 0) {
            current_step = 7;
        }
        set_motor_coils(half_step[current_step]);
    }
}

// Stop motor (turn off all coils)
void stop_motor(void) {
    COIL1 = 0;
    COIL2 = 0;
    COIL3 = 0;
    COIL4 = 0;
}

// Timer 0 interrupt service routine
void timer0_isr(void) interrupt 1 {
    static unsigned int step_timer = 0;
    
    // Reload timer with current speed setting
    TH0 = speed_reload[speed_level];
    TL0 = speed_reload[speed_level];
    
    step_timer++;
    
    // Execute step at regular intervals (every 100 timer interrupts)
    if(step_timer >= 100) {
        step_timer = 0;
        
        if(motor_enable) {
            if(motor_direction == 0) {
                step_forward();
            } else {
                step_backward();
            }
        }
    }
}

// Initialize motor
void motor_init(void) {
    // Initialize all coils to OFF
    stop_motor();
    
    // Initialize buttons with pull-up
    DIR_BUTTON = 1;
    SPEED_BUTTON = 1;
    
    // Set initial direction and mode
    motor_direction = 0;
    step_mode = 0;
    current_step = 0;
    motor_enable = 1;
}

// Initialize Timer 0
void timer0_init(void) {
    // Configure Timer 0 in Mode 2 (8-bit auto-reload)
    TMOD |= 0x02;
    
    // Set initial timer value
    TH0 = speed_reload[speed_level];
    TL0 = speed_reload[speed_level];
    
    // Enable Timer 0 interrupt
    ET0 = 1;
    
    // Enable global interrupts
    EA = 1;
    
    // Start Timer 0
    TR0 = 1;
}

// Check button press with debouncing
unsigned char check_button(sbit button) {
    static unsigned char last_state[2] = {1, 1};
    static unsigned int debounce_counter[2] = {0, 0};
    unsigned char button_index = (button == DIR_BUTTON) ? 0 : 1;
    unsigned char current_state = button;
    
    if(current_state == 0 && last_state[button_index] == 1) {
        debounce_counter[button_index]++;
        if(debounce_counter[button_index] > 5) {
            debounce_counter[button_index] = 0;
            last_state[button_index] = 0;
            return 1;
        }
    } else if(current_state == 1) {
        last_state[button_index] = 1;
        debounce_counter[button_index] = 0;
    }
    
    return 0;
}

// Simple delay function
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++) {
        for(j = 0; j < 1275; j++);
    }
}

// Main function
void main(void) {
    unsigned char dir_button_pressed = 0;
    unsigned char speed_button_pressed = 0;
    
    // Initialize motor and timer
    motor_init();
    timer0_init();
    
    // Main loop - handle button inputs
    while(1) {
        // Check direction button
        if(check_button(DIR_BUTTON)) {
            if(!dir_button_pressed) {
                motor_direction = ~motor_direction; // Toggle direction
                dir_button_pressed = 1;
            }
        } else {
            dir_button_pressed = 0;
        }
        
        // Check speed button
        if(check_button(SPEED_BUTTON)) {
            if(!speed_button_pressed) {
                // Cycle through speed levels
                speed_level++;
                if(speed_level > 3) {
                    speed_level = 0;
                }
                speed_button_pressed = 1;
            }
        } else {
            speed_button_pressed = 0;
        }
        
        // Small delay for button debouncing
        delay_ms(10);
    }
}

