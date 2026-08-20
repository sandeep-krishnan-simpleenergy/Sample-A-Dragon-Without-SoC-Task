/*
 * flash_driver.c
 *
 *  Created on: Jul 26, 2022
 *      Author: Subhash Bansal
 */


#include "flash_driver.h"



uint64_t readpage[512];
uint8_t FlashWriteCpltFlag,FlashWriteErrorFlag;
void HAL_FLASH_EndOfOperationCallback(uint32_t ReturnValue)
{
	FlashWriteCpltFlag=0;
}
void HAL_FLASH_OperationErrorCallback(uint32_t ReturnValue)
{
	FlashWriteErrorFlag=0;
}
/*
 *  this function will return page number for the given flash address
 *  return page number based on bank
 */
uint32_t flashgetpage( uint32_t adr)
{

	uint32_t pagenumber;
//	if(adr>=0x8020000)               // 0x802 0000  is base addr of bank 2 i.e page 1
//	{
//	pagenumber=(adr-0x08020000)/0x800;    // 0x800 is the size of single page
//	}
//	else
	{
		pagenumber=(adr-0x08000000)/0x1000;  // 0x800 0000 is base addr of bank1 i.e. page 1
	}
	return pagenumber;
}

/*
 * @description this function will write data into the flash memory
 * based on address size data
 */
uint32_t flash_code;
void flashwrite(uint32_t addr, uint64_t data[], uint32_t noofbytes)
{

	FLASH_EraseInitTypeDef EraseInit;
	uint8_t i=0;
	uint32_t pgerror;
	HAL_StatusTypeDef checkflash;
	HAL_FLASH_Unlock();

//if(addr>=0x8020000)
{
//	EraseInit.Banks=FLASH_BANK_2;

}
//else
{
	EraseInit.Banks=FLASH_BANK_1;
}
	EraseInit.NbPages=flashgetpage(addr+noofbytes)-flashgetpage(addr)+1;

	EraseInit.Page=flashgetpage(addr);

	EraseInit.TypeErase=FLASH_TYPEERASE_PAGES;
/*
 * Read entire page and store in a sram as backup to prevent data lose
 */
	flashreadpage(addr,readpage);   /// read page before erase


	checkflash=HAL_FLASHEx_Erase(&EraseInit,&pgerror);

	if(checkflash!=HAL_OK)
	{
		Error_Handler();
	}


	HAL_FLASH_Lock();
	HAL_FLASH_Unlock();
	 __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_ALL_ERRORS);


	 for(i=0;i<noofbytes/8;i++)
	 {

		if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD,addr+i*8,data[i])!=HAL_OK)
		{
			flash_code=HAL_FLASH_GetError();
		}
	 }


	/*
	 * write backupdata into the page
	 */
//	flashwritepage(addr,readpage);
	HAL_FLASH_Lock();
}
/*
 * This function read entire page and store it as backup
 * usually used before page erase
 */
void flashreadpage(uint32_t addr,uint64_t readpage[] )
{
	uint8_t page=0;
	uint32_t bank=0;
	uint32_t pagebaseaddr=0;
    uint16_t i=0;
//	if(addr>=0x08020000)
//	{bank=0x20000;
//	}
//	else
	{
		bank=0;
	}

	page=flashgetpage(addr);

	pagebaseaddr=0x08000000+bank+(page*0x1000);

	for(i=0;i<512;i++)
	{
		readpage[i]= *(uint64_t *)(pagebaseaddr+8*i);
	}
}

/*
 * @description- /*
 * This function write backupdata
 * usually used after new data write */

void flashwritepage(uint32_t addr,uint64_t readpage[] )
{
	uint8_t page=0;
	uint32_t pagebaseaddr=0;
    uint16_t i=0;


	page=flashgetpage(addr);
	pagebaseaddr=0x08000000+(page*0x1000);

	for(i=0;i<512;i++)
	{
		if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD,pagebaseaddr+8*i,readpage[i])!=HAL_OK)
		{
			Error_Handler();
		}
	}
}

void flashread(uint32_t addr, uint32_t noofbytestoread, uint64_t data[])
{
	    uint16_t i=0;

		for(i=0;i<noofbytestoread/8;i++)
		{
			data[i]= *(uint64_t *)(addr+8*i);
		}
}

