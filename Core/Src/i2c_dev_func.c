#include "i2c_dev_func.h"
#include "i2c_bus_func.h"
#include "stm32f3xx_hal.h"

void read_mfg_reg() {
  uint8_t mfg[2] = {0,0};
  uint8_t mfg_register = MFG_REG;
  i2c_reset();
  i2c_transmit_data(PERIPHERAL_ADDRESS,mfg_register,NULL,0);
  i2c_receive_data(PERIPHERAL_ADDRESS,mfg_register,mfg, 2);
  generate_stop();
}

uint32_t read_ambient_temp_reg() {
  uint8_t temp[] = {0,0};
  //uint8_t ambient_reg = AMBIENT_REG;
  uint8_t ambient_reg = 0x7;
  uint32_t Temperature = 0;
  i2c_reset();
  i2c_transmit_data(PERIPHERAL_ADDRESS,ambient_reg,temp,1);
  i2c_receive_data(PERIPHERAL_ADDRESS,ambient_reg,temp, 2);
  generate_stop();

  temp[0] &= 0x1F;
  if ((temp[0] & 0x10) == 0x10) { //TA < 0°C
  temp[0] = temp[0] & 0x0F; //Clear SIGN
  Temperature = 256 - (temp[0] * 16 + temp[1] / 16);
} else { //TA ³ 0°C
Temperature = (temp[0] * 16 + temp[1] / 16);
}
return Temperature;
}