#include <stddef.h>
#include "display.h"
#include "i2c.h"

// Assuming these are the commands or register addresses for the Zen cape display.
#define DISPLAY_I2C_ADDRESS 0x20 // Replace with the actual I2C address of your display

// Segment patterns for numbers 0-9, each number mapped to two bytes for the 14-segment display
static const unsigned char segment_patterns[10][2] = {
    {0x3F, 0x00}, // 0
    {0x06, 0x00}, // 1
    {0x5B, 0x00}, // 2
    {0x4F, 0x00}, // 3
    {0x66, 0x00}, // 4
    {0x6D, 0x00}, // 5
    {0x7D, 0x00}, // 6
    {0x07, 0x00}, // 7
    {0x7F, 0x00}, // 8
    {0x6F, 0x00}  // 9
};

void display_init(void) {
    i2c_init(); // Initialize the I2C bus
    // Any specific initialization commands for your display can be sent here
}

void display_show_number(int number) {
    // Ensure the number is within 0-9; handle other numbers as you see fit
    if (number < 0 || number > 9) {
        // Handle invalid number; you might choose to clear the display or show an error
        number = 0; // Default to 0 or some error code
    }

    unsigned char pattern[2] = {
        segment_patterns[number][0], // High byte for the segments
        segment_patterns[number][1]  // Low byte for the segments
    };

    // Write both bytes to the I2C device
    i2c_write_bytes(DISPLAY_I2C_ADDRESS, pattern, 2);
}