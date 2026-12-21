#ifndef SPI_DRIVER
#define SPI_DRIVER

void chip_select(void);
void spi_data_send(uint8_t data);
uint8_t spi_data_receive(void);

#endif // !SPI_DRIVER
