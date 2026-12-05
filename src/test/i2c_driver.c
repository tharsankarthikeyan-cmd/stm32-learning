#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "timing.h"
#include "stm32f103xb.h"
#include "i2c_driver.h"

void flush_i2c(void){
  SET_BIT(GPIOB->ODR, 5);
  SET_BIT(GPIOB->ODR, 6);
  for(uint8_t i = 0; i < 18; i++){
    GPIOB->ODR ^= (1UL << 5);
    delay(100000);
  }
}

void start_condition(void){
  CLEAR_BIT(GPIOB->ODR,6); // Bring the SCL Line Low
  delay(100000);
  CLEAR_BIT(GPIOB->ODR,5); // Bring the SDA Line Low
}

void stop_condition(){
  CLEAR_BIT(GPIOB->ODR, 5); // Ensure that the Clock is Low
  CLEAR_BIT(GPIOB->ODR, 6); // Bring the SDA Low
  SET_BIT(GPIOB->ODR, 5); // Clock the SCL HIGH
  delay(100000);
  SET_BIT(GPIOB->ODR, 6); // Let the SDA Go high during SCL High
}

void data_send(uint8_t frame){
  for(uint8_t i = 0; i <= 7; i++){
    CLEAR_BIT(GPIOB->ODR,5); // Ensure that the SCL is LOW
    uint8_t new_frame = (frame >> (7-i)) & 0x1; // Take the MSB from the given Data frame
    if (new_frame){
      SET_BIT(GPIOB->ODR,6); // Load the data into the SDA line
    }
    else{
      CLEAR_BIT(GPIOB->ODR,6); // Load the data into the SDA Line
    }
    delay(100000);
    SET_BIT(GPIOB->ODR,5); // On RISE of SCL, The Slave Featches the Data on the SDA Line
    delay(100000);
  }

  // ACK Stage
  CLEAR_BIT(GPIOB->ODR, 5); // Ensure that the SCL Line is LOW 
  SET_BIT(GPIOB->ODR, 6); // Release the SDA, So that the data from the Slave ACK can be put on the SDA Line
  delay(100000);
  SET_BIT(GPIOB->ODR, 5); // Release the SCL line

  // Read the Data from the SDA now to check ACK
  if(!(GET_BIT(GPIOB->IDR, 6))){
    CLEAR_BIT(GPIOC->ODR, 13);
  }
}


// Used when we particularly change the order of data transfer from Read to Write or Write to Read
void repeated_start(void){
  CLEAR_BIT(GPIOB->ODR, 5); // Ensure that the SCL Line is low
  SET_BIT(GPIOB->ODR, 6); // Release the SDA Line
  delay(100000);
  SET_BIT(GPIOB->ODR, 5); // Release the SCL Line
  delay(100000);
  CLEAR_BIT(GPIOB->ODR, 6); // Pull the SDA Line down when the SCL Line is high to Ensure Repeated Start
  delay(100000);
}

void data_receive(void){
  uint8_t data_frame = 0; // Init data_frame to zero
  for(uint8_t i = 0; i < 8; i++){
    CLEAR_BIT(GPIOB->ODR, 5); // Ensure the SCL Line Low, During this step the Slave puts the data on th SDA Line
    delay(1000000);
    SET_BIT(GPIOB->ODR, 5); // Release the Clock to Create a RISE
    delay(1000000);
    data_frame = (data_frame << 1) | GET_BIT(GPIOB->IDR, 6); // Read the data from the SDA Line
  }
  if (data_frame == 0x70){
    CLEAR_BIT(GPIOC->ODR, 13);
  }
  CLEAR_BIT(GPIOB->ODR, 5); // Ensure that SCL is LOW
  SET_BIT(GPIOB->ODR, 6); // Make the NACK on SDA
  delay(100000);
  SET_BIT(GPIOB->ODR, 5); // Let the SCL go High and Clock it, The slave registers the NACK
}
