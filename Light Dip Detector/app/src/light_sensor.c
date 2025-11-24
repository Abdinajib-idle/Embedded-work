#include "adc.h" // Ensure this path is correct based on your project structure
#include <unistd.h> // For sleep and usleep
#include <stdio.h>

#define LIGHT_SENSOR_CHANNEL 0

void display_init(); // Initialize your display here
void display_number(int number); // Display the number on the 14-segment display

int main() {
    adc_init(); // Initialize ADC
    display_init(); // Initialize display

    int current_light, previous_light = adc_read(LIGHT_SENSOR_CHANNEL);
    int dips = 0;
    const int sampling_period_us = 10000; // Adjust based on your requirements

    while (1) {
        dips = 0;
        for (int i = 0; i < 100; ++i) { // Sample 100 times per second
            current_light = adc_read(LIGHT_SENSOR_CHANNEL);
            if (current_light < previous_light) {
                ++dips; // Increment dip counter if current reading is less than the previous one
            }
            previous_light = current_light;
            usleep(sampling_period_us); // Sleep for 10ms (10000us)
        }
        display_number(dips); // Display the count of dips
    }
}

void display_init() {
    // Your display initialization code here
}

void display_number(int number) {
    // Code to display `number` on the 14-segment display
}