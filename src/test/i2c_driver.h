#ifndef I2C_DRIVER_H
#define I2C_DRIVER_H

void flush_i2c(void);
void start_condition(void);
void repeated_start(void);
void data_receive(void);
void stop_condition(void);
void data_send(uint8_t frame);

#endif // !I2C_DRIVER_H
