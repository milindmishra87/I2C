/*MCP9808 specific regs*/
#ifndef __I2C_DEV_H
#define __I2C_DEV_H

#include "i2c_bus_func.h"

#define PERIPHERAL_ADDRESS 0x18
#define MFG_REG            0x6
#define AMBIENT_REG        0x5

void read_mfg_reg();
uint32_t read_ambient_temp_reg();

#endif