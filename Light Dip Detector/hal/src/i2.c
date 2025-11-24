#include "i2c.h"
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

static int i2c_fd = -1;

void i2c_init(void) {
    const char *i2c_device = "/dev/i2c-0"; // Change this to match your I2C device

    // Open the I2C bus for communication
    i2c_fd = open(i2c_device, O_RDWR);
    if (i2c_fd < 0) {
        perror("Failed to open I2C bus");
        // Handle error appropriately, possibly by exiting or returning an error code
    }
}

void i2c_write_bytes(unsigned char address, unsigned char* bytes, size_t length) {
    if (i2c_fd < 0) {
        fprintf(stderr, "I2C bus not initialized\n");
        return;
    }
    
    if (ioctl(i2c_fd, I2C_SLAVE, address) < 0) {
        perror("Failed to set I2C slave address");
        return;
    }
    
    if ((size_t)write(i2c_fd, bytes, length) != length) {
        perror("Failed to write to I2C bus");
        // Handle error appropriately, possibly by exiting or returning an error code
    }
}