/*
 * 8052 Microcontroller - Stepper Motor Driver Example
 * Controls a 4-wire stepper motor (unipolar or bipolar)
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

// Direction and speed variables
unsigned char motor_direction = 0;  // 0 = clockwise, 1 = counter-clockwise
unsigned char step_mode = 0;         // 0 = full step, 1 = half step
unsigned int step_delay = 10;        // Delay between steps (ms)
unsigned char current_step = 0;      // Current step position

// Full step sequence (4 steps) - Wave Drive
unsigned char full_step_wave[4] = {
    0x09,  // 1001 - Coil1 and Coil4 ON
    0x03,  // 0011 - Coil1 and Coil2 ON
    0x06,  // 0110 - Coil2 and Coil3 ON
    0x0C   // 1100 - Coil3 and Coil4 ON
};

// Full step sequence (4 steps) - Two Phase
unsigned char full_step_two[4] = {
    0x0B,  // 1011 - Coil1, Coil2, Coil4 ON
    0x07,  // 0111 - Coil1, Coil2, Coil3 ON
    0x0E,  // 1110 - Coil2, Coil3, Coil4 ON
    0x0D   // 1101 - Coil1, Coil3, Coil4 ON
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

// Simple delay function
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++) {
        for(j = 0; j < 1275; j++); // Approximate 1ms delay at 12MHz
    }
}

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
    delay_ms(step_delay);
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
    delay_ms(step_delay);
}

// Move motor one step in current direction
void step_motor(void) {
    if(motor_direction == 0) {
        step_forward();
    } else {
        step_backward();
    }
}

// Stop motor (turn off all coils)
void stop_motor(void) {
    COIL1 = 0;
    COIL2 = 0;
    COIL3 = 0;
    COIL4 = 0;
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
}

// Check button press with debouncing
unsigned char check_button(sbit button) {
    static unsigned char last_state[2] = {1, 1};
    static unsigned int debounce_counter[2] = {0, 0};
    unsigned char button_index = (button == DIR_BUTTON) ? 0 : 1;
    unsigned char current_state = button;
    
    if(current_state == 0 && last_state[button_index] == 1) {
        // Button pressed
        debounce_counter[button_index]++;
        if(debounce_counter[button_index] > 5) {
            debounce_counter[button_index] = 0;
            last_state[button_index] = 0;
            return 1; // Button pressed
        }
    } else if(current_state == 1) {
        last_state[button_index] = 1;
        debounce_counter[button_index] = 0;
    }
    
    return 0;
}

// Main function
void main(void) {
    unsigned int step_count = 0;
    unsigned char dir_button_pressed = 0;
    unsigned char speed_button_pressed = 0;
    
    // Initialize motor
    motor_init();
    
    // Main loop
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
                // Cycle through speeds: 10ms, 5ms, 2ms, 1ms
                if(step_delay == 10) {
                    step_delay = 5;
                } else if(step_delay == 5) {
                    step_delay = 2;
                } else if(step_delay == 2) {
                    step_delay = 1;
                } else {
                    step_delay = 10;
                }
                speed_button_pressed = 1;
            }
        } else {
            speed_button_pressed = 0;
        }
        
        // Move motor one step
        step_motor();
        
        step_count++;
        
        // Optional: Change step mode after certain number of steps
        // Uncomment to toggle between full and half step modes
        /*
        if(step_count >= 200) {
            step_mode = ~step_mode;
            step_count = 0;
            current_step = 0;
        }
        */
    }
}

