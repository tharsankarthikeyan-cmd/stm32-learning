#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "timing.h"


void delay(uint32_t delay_val){
  volatile uint32_t i = 0;
  while(i <= delay_val){
    i++;
  }
}
