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
    delay(1000000);
  }
}

void start_condition(void){
  CLEAR_BIT(GPIOB->ODR,6); // Bring the SCL Line Low
  delay(1000000);
  CLEAR_BIT(GPIOB->ODR,5); // Bring the SDA Line Low
}

void stop_condition(){
  SET_BIT(GPIOC->ODR, 6);
}

void data_send(uint8_t frame){
  for(uint8_t i = 0; i <= 7; i++){
    CLEAR_BIT(GPIOB->ODR,5);
    uint8_t new_frame = (frame >> (7-i)) & 0x1;
    if (new_frame){
      SET_BIT(GPIOB->ODR,6);
    }
    else{
      CLEAR_BIT(GPIOB->ODR,6);
    }
    delay(1000000);
    SET_BIT(GPIOB->ODR,5);
    delay(1000000);
  }

  CLEAR_BIT(GPIOB->ODR, 5);
  SET_BIT(GPIOB->ODR, 6);
  delay(1000000);
  SET_BIT(GPIOB->ODR, 5);

  if(!(GET_BIT(GPIOB->IDR, 6))){
    CLEAR_BIT(GPIOC->ODR, 13);
  }
}
