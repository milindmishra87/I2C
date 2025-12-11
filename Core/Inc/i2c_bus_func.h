/*I2C SPECIFIC FUNCTIONS*/
#ifndef __I2C_FN_H
#define __I2C_FN_H

#include "stm32f3xx_hal.h"
#include "stm32f3xx_hal_i2c.h"

#define MCO_Pin GPIO_PIN_0
#define MCO_GPIO_Port GPIOF
#define VCP_TX_Pin GPIO_PIN_2
#define VCP_TX_GPIO_Port GPIOA
#define SWDIO_Pin GPIO_PIN_13
#define SWDIO_GPIO_Port GPIOA
#define SWCLK_Pin GPIO_PIN_14
#define SWCLK_GPIO_Port GPIOA
#define VCP_RX_Pin GPIO_PIN_15
#define VCP_RX_GPIO_Port GPIOA

/*User Defined Macros*/
#define I2C1_ADD 0x40005400
#define START_BIT (1<<13)
#define STOP_BIT (1<<14)
#define SB_BIT (1<<15)
#define ADDR_BIT (1<<3)
#define ADDR_CLR_BIT (1<<3)
#define TX_READY_BIT (1<<0)
#define RX_READY_BIT (1<<2)
#define PE_ENABLE_BIT (1<<0)
#define READ_ENABLE_BIT (1<<10)
#define NACK_BIT        (1<<4)
#define TC_BIT         (1<<6)

void Error_Handler(void);

void init_i2c();
void i2c_transmit_data(uint8_t deviceadd, uint8_t reg, uint8_t *data, uint8_t num_bytes);
void i2c_receive_data(uint8_t deviceadd, uint8_t reg, uint8_t *data, uint8_t num_bytes);
void write_data(uint8_t *data, uint8_t num_bytes);
void read_data(uint8_t *data, uint8_t num_byte);
void generate_stop();
void i2c_reset();

#endif
