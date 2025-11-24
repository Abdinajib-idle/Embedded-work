#include "adc.h"
#include "i2c.h"
#include "light_sensor.h"
#include "display.h"

int main() {
    // Initialize ADC and I2C for the light sensor and display
    adc_init();
    i2c_init();
    light_sensor_init();
    display_init();

    // Main loop
    while (1) {
        // Read the current light intensity
        int light_intensity = light_sensor_read();

        // For demonstration, simply show the light intensity on the display
        // Assuming the display_show_number function can handle the value directly
        // You might need to scale or map the light_intensity value to a suitable range for your display
        display_show_number(light_intensity);

        // Add a delay as needed to make the display readable
        sleep(1); // Sleep for 1 second
    }

    // Cleanup (though typically this program would be designed to run indefinitely)
    i2c_close();
    // No adc_close() or light_sensor_close() in the provided code, but add them if you implement such functions

    return 0;
}