#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "stm32f103xb.h"
#include "timing.h"
#include "i2c_driver.h"
#include "spi_driver.h"

void int_handler(){
  CLEAR_BIT(GPIOC->ODR , 13);
  SET_BIT(EXTI->PR, 1);
}

void setup_gpio(){
  // Define the required registers
  volatile uint32_t* nvic_iser = (volatile uint32_t*)0xE000E100;
  volatile uint8_t* nvic_ipr1 = (volatile uint8_t*)0xE000E400;

  // Turn on the Clock for the Port A, B and C
  SET_BIT(RCC_REGS->APB2ENR, 2);
  SET_BIT(RCC_REGS->APB2ENR, 4);
  SET_BIT(RCC_REGS->APB2ENR, 3);

  // Clear the Configuration for the GPIOA Port 0 and Port 1 and GPIOC Port 13 and GPIOB Port 5
  GPIOA->CRL &= ~(0xF); // GPIOA Port 0
  GPIOA->CRL &= ~(0xF << 4); // GPIOA Port 1 
  GPIOC->CRH &= ~(0xF << 20); // GPIOC Port 13
  GPIOB->CRL &= ~(0xF << 20); // GPIOB Port 5
  GPIOB->CRL &= ~(0xF << 24); // GPIOB Port 6
  // Ports for SPI Protocol
  // MOSI: Port A12
  // MISO: Port A11
  // CLK: Port A10
  // CS: Port A9
  GPIOA->CRH &= ~(0xFFFF << 4);

  // Set the Configuration for the GPIOA Port 0 to 0001: Output Mode, 10MHz Max and Push-Pull Mode
  // Set the Configuration for the GPIOA Port 1 to 1000: Input Mode, Push-Pull 
  // Set the Configuration for the GPIOC Port 13 to 0001: Output Mode, 10MHz Max and Push-Pull Mode
  // Set the Configuration for the GPIOB Port 5 to 0101: Output Mode, Open Drain, 10MHz Max Speed
  // Set the Configuration for the GPIOA Port 15,12,11,10 to 0001: Output Mode, Push-Pull, 10MHz Max Speed
  SET_BIT(GPIOA->CRL, 0);
  SET_BIT(GPIOA->CRL, 7);
  SET_BIT(GPIOC->CRH, 20);
  SET_BIT(GPIOB->CRL, 20);
  SET_BIT(GPIOB->CRL, 22);
  SET_BIT(GPIOB->CRL, 24);
  SET_BIT(GPIOB->CRL, 26);

  // SPI: MOSI, MISO, CLK, CS
  SET_BIT(GPIOA->CRH, 8);
  SET_BIT(GPIOA->CRH, 14); // Input Line Back to Reset Value
  SET_BIT(GPIOA->CRH, 16);
  SET_BIT(GPIOA->CRH, 4);

  // Write to the GPIOA ODR Register to set the default state of the setup of input or output. High for Now.
  SET_BIT(GPIOA->ODR, 0);
  SET_BIT(GPIOA->ODR, 1);
  SET_BIT(GPIOC->ODR, 13);
  SET_BIT(GPIOB->ODR, 5);
  SET_BIT(GPIOB->ODR, 6);
  // SPI
  SET_BIT(GPIOA->ODR, 12); // MOSI LINE HIGH INITIALLY
  //SET_BIT(GPIOA->ODR, 11); // MISO LINE: UNCONFIGURED
  CLEAR_BIT(GPIOA->ODR, 10); // CLK: HIGH INITIALLY
  SET_BIT(GPIOA->ODR, 9); // /CS HIGH INITIALLY
  

  // Configuring the AFIO for Interrupts
  // Enabling the AFIO Clock
  SET_BIT(RCC_REGS->APB2ENR, 1);

  // Turn on the EXT1 Line for PA1
  AFIO->EXTICR[1] &= ~(0xF << 4);

  // Unmask the Interrupt for the EXT1
  SET_BIT(EXTI->IMR, 1);

  // Set the Type of the Interrupts to FTSR (Falling Edge Trigger)
  SET_BIT(EXTI->FTSR, 1);

  // Configure the NVIC
  // Set the 7th bit of ISER to 1;
  //*nvic_iser |= (1 << 7);
  SET_BIT(*nvic_iser,7);

  // Clear the Interrupts for bit 7 via the IPR.
  nvic_ipr1[7] &= ~(0xF << 4);
}

void main(){
  // Turn on the HSION, The High Speed Internal Oscillator
  SET_BIT(RCC_REGS->CR,0); 

  // Check if the HSIRDY bit is SET
  while(!(GET_BIT(RCC_REGS->CR,1)));

  // Set the PLL Source as the Internal High Speed Oscillator
  CLEAR_BIT(RCC_REGS->CFGR,16);

  // Set the PLL Multiplication as 2
  RCC_REGS->CFGR &= (0xF << 18); // Clear the bitfield
  //RCC_REGS->CFGR |= (0x2 << 18); // Set the Multiplication factor as 2
  SET_BIT(RCC_REGS->CFGR, 20);

  // Turn on the PLL
  SET_BIT(RCC_REGS->CR, 24);

  // Blocking loop to check the PLLRDY
  while(!(GET_BIT(RCC_REGS->CR,25)));

  // Clear the SW Clocking two bits to choose the HSI by default
  RCC_REGS->CFGR &= ~(0x3);

  // Set the bit two to form the 10 to get the PLL as the clock source.
  SET_BIT(RCC_REGS->CFGR,1);

  setup_gpio();

  // Common for Both
  flush_i2c();
  start_condition();
  // data_send(0x81); // Device Address with Write;
  // delay(100000);
  // stop_condition();
  // delay(100000);
  // data_send(0x02); // Register Address for Bus Voltage
  // delay(100000);
  // repeated_start();
  // delay(100000);
  // data_send(0x81);
  // delay(100000);
  // data_receive();



  // For The IMU
  // data_send(0xD0);
  // delay(100000);
  // GPIOC->ODR ^= (1UL << 13);
  // data_send(0x75);
  // delay(100000);
  // GPIOC->ODR ^= (1UL << 13);
  // repeated_start();
  // data_send(0xD1);
  // delay(100000);
  // GPIOC->ODR ^= (1UL << 13);
  // data_receive();
  // stop_condition();
  
  // For the SSD1306 Display
  // data_send(0x78);
  // data_send(0x00);
  // data_send(0x8D);
  // data_send(0x14);
  // data_send(0xAF);
  // data_send(0xA5);
  // stop_condition();
  
  chip_select();
  spi_data_send(0x9F);
  uint8_t ben = spi_data_receive();
  uint8_t swe = spi_data_receive();
  uint8_t puri = spi_data_receive();
  if(ben == 0xEF){
    GPIOC->ODR ^= (1UL << 13);
    delay(1000000);
  }
  if(swe == 0x40){
    GPIOC->ODR ^= (1UL << 13);
    delay(1000000);
  }
  if(puri == 0x17){
    GPIOC->ODR ^= (1UL << 13);
    delay(1000000);
  }

  while(1){
    GPIOA->ODR ^= (1UL);
    // GPIOA->ODR ^= (1UL << 12);
    // GPIOA->ODR ^= (1UL << 11);
    // GPIOA->ODR ^= (1UL << 10);
    // GPIOA->ODR ^= (1UL << 9);

    delay(1000000);
  }
}

