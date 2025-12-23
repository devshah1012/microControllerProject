/*
 * 8052 Microcontroller - Advanced Stepper Motor Driver
 * Features:
 * - Multiple step modes (Wave, Full Step, Half Step, Microstep simulation)
 * - Precise position control
 * - Speed ramping (acceleration/deceleration)
 * - Step counting and position tracking
 * Motor coils connected to Port 1 (P1.0 - P1.3)
 */

#include <reg52.h>

// Stepper motor control pins (4 coils)
sbit COIL1 = P1^0;  // Coil A+
sbit COIL2 = P1^1;  // Coil A-
sbit COIL3 = P1^2;  // Coil B+
sbit COIL4 = P1^3;  // Coil B-

// Motor control variables
unsigned char current_step = 0;
unsigned char step_mode = 0;  // 0=Wave, 1=Full, 2=Half
signed long position = 0;      // Current position in steps
signed long target_position = 0;
unsigned char motor_running = 0;

// Speed control
unsigned int current_delay = 20;  // Current step delay (ms)
unsigned int min_delay = 1;       // Minimum delay (fastest speed)
unsigned int max_delay = 50;       // Maximum delay (slowest speed)
unsigned int ramp_steps = 10;     // Steps for acceleration

// Wave Drive sequence (4 steps, lowest torque, most efficient)
unsigned char wave_drive[4] = {
    0x09,  // 1001 - Only Coil1 and Coil4
    0x03,  // 0011 - Only Coil1 and Coil2
    0x06,  // 0110 - Only Coil2 and Coil3
    0x0C   // 1100 - Only Coil3 and Coil4
};

// Full Step sequence (4 steps, higher torque)
unsigned char full_step[4] = {
    0x0B,  // 1011 - Coil1, Coil2, Coil4
    0x07,  // 0111 - Coil1, Coil2, Coil3
    0x0E,  // 1110 - Coil2, Coil3, Coil4
    0x0D   // 1101 - Coil1, Coil3, Coil4
};

// Half Step sequence (8 steps, highest resolution)
unsigned char half_step[8] = {
    0x09,  // 1001
    0x0B,  // 1011
    0x03,  // 0011
    0x07,  // 0111
    0x06,  // 0110
    0x0E,  // 1110
    0x0C,  // 1100
    0x0D   // 1101
};

// Set motor coils based on pattern
void set_motor_coils(unsigned char pattern) {
    COIL1 = (pattern & 0x01) ? 1 : 0;
    COIL2 = (pattern & 0x02) ? 1 : 0;
    COIL3 = (pattern & 0x04) ? 1 : 0;
    COIL4 = (pattern & 0x08) ? 1 : 0;
}

// Move one step forward
void step_forward(void) {
    unsigned char pattern;
    
    switch(step_mode) {
        case 0: // Wave Drive
            pattern = wave_drive[current_step];
            current_step = (current_step + 1) % 4;
            break;
        case 1: // Full Step
            pattern = full_step[current_step];
            current_step = (current_step + 1) % 4;
            break;
        case 2: // Half Step
            pattern = half_step[current_step];
            current_step = (current_step + 1) % 8;
            break;
        default:
            pattern = 0;
            break;
    }
    
    set_motor_coils(pattern);
    position++;
}

// Move one step backward
void step_backward(void) {
    unsigned char pattern;
    
    switch(step_mode) {
        case 0: // Wave Drive
            current_step = (current_step - 1 + 4) % 4;
            pattern = wave_drive[current_step];
            break;
        case 1: // Full Step
            current_step = (current_step - 1 + 4) % 4;
            pattern = full_step[current_step];
            break;
        case 2: // Half Step
            current_step = (current_step - 1 + 8) % 8;
            pattern = half_step[current_step];
            break;
        default:
            pattern = 0;
            break;
    }
    
    set_motor_coils(pattern);
    position--;
}

// Stop motor
void stop_motor(void) {
    COIL1 = 0;
    COIL2 = 0;
    COIL3 = 0;
    COIL4 = 0;
    motor_running = 0;
}

// Calculate step delay with acceleration/deceleration
unsigned int calculate_delay(signed long steps_remaining) {
    unsigned int delay;
    unsigned long abs_steps = (steps_remaining < 0) ? -steps_remaining : steps_remaining;
    
    if(abs_steps > ramp_steps) {
        // At constant speed
        delay = min_delay;
    } else {
        // Ramping (acceleration or deceleration)
        delay = max_delay - ((max_delay - min_delay) * (ramp_steps - abs_steps) / ramp_steps);
        if(delay < min_delay) delay = min_delay;
    }
    
    return delay;
}

// Move to target position with speed ramping
void move_to_position(signed long target) {
    signed long steps_remaining;
    unsigned int delay;
    
    target_position = target;
    motor_running = 1;
    
    while(motor_running) {
        steps_remaining = target_position - position;
        
        if(steps_remaining == 0) {
            stop_motor();
            break;
        }
        
        // Calculate delay with ramping
        delay = calculate_delay(steps_remaining);
        
        // Move one step
        if(steps_remaining > 0) {
            step_forward();
        } else {
            step_backward();
        }
        
        // Delay based on current speed
        delay_ms(delay);
    }
}

// Move specified number of steps
void move_steps(signed long steps) {
    target_position = position + steps;
    move_to_position(target_position);
}

// Set step mode
void set_step_mode(unsigned char mode) {
    if(mode <= 2) {
        step_mode = mode;
        current_step = 0;
    }
}

// Initialize motor
void motor_init(void) {
    stop_motor();
    position = 0;
    target_position = 0;
    current_step = 0;
    step_mode = 0;
}

// Simple delay function
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++) {
        for(j = 0; j < 1275; j++);
    }
}

// Main function - Example usage
void main(void) {
    // Initialize motor
    motor_init();
    
    // Set step mode (0=Wave, 1=Full, 2=Half)
    set_step_mode(2);  // Use half step for better resolution
    
    // Example 1: Move 200 steps forward
    move_steps(200);
    delay_ms(1000);
    
    // Example 2: Move back to position 0
    move_to_position(0);
    delay_ms(1000);
    
    // Example 3: Move to position 100
    move_to_position(100);
    delay_ms(1000);
    
    // Example 4: Continuous rotation
    while(1) {
        // Rotate 360 degrees (assuming 200 steps per revolution)
        move_steps(200);
        delay_ms(500);
        
        // Rotate back
        move_steps(-200);
        delay_ms(500);
    }
}

