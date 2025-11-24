// Include the ADC header
#include "adc.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define A2D_FILE_PATH "/sys/bus/iio/devices/iio:device0/in_voltage%d_raw"

void adc_init(void) {
    // Initial setup can be placed here if needed
}

int adc_read(int channel) {
    int fd;
    char buf[256];
    char val[64];
    snprintf(buf, sizeof(buf), A2D_FILE_PATH, channel);
    fd = open(buf, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open ADC device file");
        return -1;
    }
    if (read(fd, val, sizeof(val) - 1) < 0) {
        perror("Failed to read from ADC device file");
        close(fd);
        return -1;
    }
    val[sizeof(val) - 1] = '\0';
    close(fd);
    return atoi(val);
}