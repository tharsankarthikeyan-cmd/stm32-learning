#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "timing.h"
#include "stm32f103xb.h"
#include "i2c_driver.h"

void start_condition(void){
  SET_BIT(GPIOB->ODR,5); // Bring the SCL Line Low
  delay(1000000);
  SET_BIT(GPIOB->ODR,6); // Bring the SDA Line Low
}
