#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "stm32f103xb.h"

void start_condition(void){
  CLEAR_BIT(GPIOB_ODR,5); // Bring the SCL Line Low
  CLEAR_BIT(GPIOB_ODR,6); // Bring the SDA Line Low
}
