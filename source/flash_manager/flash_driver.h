/*
 * flash_driver.h
 *
 *  Created on: Jul 26, 2022
 *      Author: Subhash Bansal
 */

#ifndef FLASH_MANAGER_FLASH_DRIVER_H_
#define FLASH_MANAGER_FLASH_DRIVER_H_
#include "main.h"

#define startaddr 0x0803f810u               //0x0801F100u
#define endaddr   0x08040000u                 // 0x08020000u  //2kbyte
#define FLASHBANK1_ADDR 0x08000000
#define FLASHBANK2_ADDR 0x08020000

void flashwrite();
void flashInit();
void flashreadbytes();
void flashgetAddr();
uint32_t flashgetpage(uint32_t adr);
void flashreadpage(uint32_t addr,uint64_t readpage[] );
void flashwrite(uint32_t addr, uint64_t data[], uint32_t noofbytes);
void flashwritepage(uint32_t addr,uint64_t readpage[] );
void flashread(uint32_t addr, uint32_t noofbytestoread, uint64_t data[]);

#endif /* FLASH_MANAGER_FLASH_WR_H_ */


