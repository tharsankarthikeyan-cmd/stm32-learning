#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "timing.h"
#include "stm32f103xb.h"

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
    if(GET_BIT(GPIOA->IDR, 11)){
      SET_BIT(GPIOC->ODR, 13);
    }
    else{
      CLEAR_BIT(GPIOC->ODR, 13);
    }
    data_buf = (data_buf << 1) | (GET_BIT(GPIOA->IDR, 11));
    delay(100000);
  }
  return data_buf;
}
