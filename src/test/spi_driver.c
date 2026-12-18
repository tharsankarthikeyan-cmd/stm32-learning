#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "timing.h"
#include "stm32f103xb.h"

void chip_select(void){
  CLEAR_BIT(GPIOB->ODR, 12); // Pulling the /CS low for Selecting the Chip
}

void spi_data_send(uint8_t data){
  // Default the MISO
  // Test 1: Oscillate the Clock
  for(uint8_t i = 0; i < 8; i++){
    SET_BIT(GPIOB->ODR, 13);
    delay(100000);
    CLEAR_BIT(GPIOB->ODR, 13);
    delay(100000);
  }
  // for(uint8_t i = 0; i < 8; i++){
  //   if((data >> (7-i)) & 0x1UL == 0x1UL){
  //     SET_BIT(GPIOB->ODR, 15);
  //   }
  //   else{
  //     CLEAR_BIT(GPIOB->ODR, 15);
  //   }
  // }
  // SET_BIT(GPIOB->ODR, 13);
  // delay(100000);
  // CLEAR_BIT(GPIOB->ODR, 13);
}

