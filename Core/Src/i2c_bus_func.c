#include "i2c_bus_func.h"
#include "stm32f3xx_hal.h"

extern I2C_TypeDef* i2c1;

void i2c_transmit_data(uint8_t deviceadd, uint8_t reg, uint8_t *data, uint8_t num_bytes) { 
  /*Setting the Device Address, NBytes */
  i2c1->CR2 = deviceadd << 1 | num_bytes  << 16;

  /*Setting peripheral register value for data transfer*/
  i2c1->TXDR = reg;

  /*Send Start Condition*/
  i2c1->CR2 |= START_BIT;

  /*Setting data in TX Reg*/
  write_data(data, num_bytes);
}

void i2c_receive_data(uint8_t deviceadd, uint8_t reg, uint8_t *data, uint8_t num_bytes) { 
  /*Setting the Device Address, NBytes */
  i2c1->CR2 = (deviceadd) << 1 | num_bytes  << 16 | READ_ENABLE_BIT;

  /*Send Start Condition*/
  i2c1->CR2 |= START_BIT;

  /*Setting data in TX Reg*/
  read_data(data, num_bytes);
}

void write_data(uint8_t *data, uint8_t num_bytes) {
  int i = 0;
  if(data == NULL) {
    return;
  }
  for(i=0;i<num_bytes;i++) {
    i2c1->TXDR = data[i];
    while(!(i2c1->ISR & TX_READY_BIT));
  }
}

void read_data(uint8_t *data, uint8_t num_bytes) {
  int i = 0;
  for(i=0;i<num_bytes;i++) {
      data[i] = i2c1->RXDR;
      HAL_Delay(50);
  }
}

void generate_stop() {
  i2c1->CR2 |= STOP_BIT;
}

void i2c_reset() {
    i2c1->CR1 &= ~PE_ENABLE_BIT;
    i2c1->CR1;
    i2c1->CR1 |= PE_ENABLE_BIT;
}