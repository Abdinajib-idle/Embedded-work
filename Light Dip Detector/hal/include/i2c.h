#ifndef I2C_H
#define I2C_H

#include <stddef.h>

// Function declarations
void i2c_init(void);
void i2c_write_bytes(unsigned char address, unsigned char* bytes, size_t length);

#endif /* I2C_H */