# SPI: Serial Peripheral Interface Protocol
The Serial Peripheral Interface Protocol has mainly 4 lines as given below
1. MOSI: Microcontroller Out, Slave In
2. MISO: Microcontroller In, Slave Out
3. Clock Lines (Controller by master)
4. Chip Select

## What does each line do?
### Microcontroller Out, Slave Out
- This line is used to tranfers data from the Microcontroller to the slave Peripheral, During Falling Edge, or the low of the clock the data is loaded into the MISO line, Then when the rising edge occurs in the clock, The slave accepts the data inside.
- But this is fundamentally just (CPHA,CPOL)=(0,0) or (CPHA, CPOL)=(1,1).
- There are other setting which maybe used here for different combinations of CPOL and CPHA
- These modes are called Mode 0, Mode 1, Mode 2, Mode 3.
- This is only used for the transfers from the Microcontroller to the Slave.
- This line must be defined as a Push-Pull Output Pin.

### Microcontroller In, Slave Out
- For a (0,0) Mode 0 or (1,1) Mode 1 Configuration, The data is loaded by the slave into the MISO line on the falling edge of the Clock Signal
- On the rising edge as set by the controller itself, After the rising edge the, data is then loaded into memory of the Microcontroller.
- This line must be defined as Floating Input Line, As defined in the manual as the reset value for every GPIO pin.
- This is only used for the tranfers from the Slave to the Microcontroller.

### Clock
- The Clock is fundamentally controlled by the Microcontroller itself, Even for receiving data, The Clock is set to HIGH and LOW based on the Speed Set by the Microcontroller.
- This is a Push-Pull Output Pin.

### Chip Select
- This line is kept normally high until a data transfer is said to begin.
- Before a data transfer begin between the Microcontroller and the Slave, The Chip Select Line is brought low and kept low until the data tranfer is complete.
- Using a Demux, We can also choose which Slave should accept the current incoming data using the Chip Select Line.
- The CS is keep low until the both the complete round about transfer is complete.

## How are the PINS configured.
- MOSI: Push-Pull Output
- MISO: Floating Input
- CLK: Push-Pull Output
- CS: Push-Pull Output

> [!NOTE]
> A general for loop based application for the SPI protocol is sufficient, An example implementation is given below.

```c

void chip_select(void){
  CLEAR_BIT(GPIOA->ODR, 9); // Pulling the /CS low for Selecting the Chip
}

void spi_data_send(uint8_t data){
  // Default the MISO
  for(uint8_t i = 0; i < 8; i++){
    CLEAR_BIT(GPIOA->ODR, 10);
    delay(100000);
    if((data >> (7-i)) & 0x1){
      SET_BIT(GPIOA->ODR, 12);
    }
    else{
      CLEAR_BIT(GPIOA->ODR, 12);
    }
    SET_BIT(GPIOA->ODR, 10);
    delay(100000);
  }
}

uint8_t spi_data_receive(void){
  uint8_t data_buf;
  CLEAR_BIT(GPIOA->ODR, 12);
  for(uint8_t i = 0; i < 8; i++){
    CLEAR_BIT(GPIOA->ODR, 10);
    delay(100000);
    SET_BIT(GPIOA->ODR, 10);
    data_buf = (data_buf << 1) | (GET_BIT(GPIOA->IDR, 11));
    delay(100000);
  }
  return data_buf;
}
```
