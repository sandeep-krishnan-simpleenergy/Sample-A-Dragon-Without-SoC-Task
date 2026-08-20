/*
 * mcu.h
 *
 *  Created on: Mar 3, 2022
 *      Author: electricals
 */

#ifndef I2C_BUS_H_
#define I2C_BUS_H_

#include"main.h"
#include "i2c_bus_cfg.h"

extern I2C_HandleTypeDef hi2c3;

void ina_i2c_write8(uint8_t data, uint8_t size);
void ina_i2c_write(uint8_t *data, uint8_t size);
void ina_i2c_read(uint8_t *buffer, uint8_t size);


#endif /* MCU_H_ */

