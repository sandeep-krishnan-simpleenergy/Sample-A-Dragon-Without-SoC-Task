/*
 * flash_manager.c
 *
 *  Created on: Jul 26, 2022
 *      Author: Subhash Bansal
 */

#include "flash_manager.h"
#include "fault_manager.h"

DataFlashValues_t DataFlashValues;

flashState_t flashState;
#define FAULTADDROFFSET 24
void sysFlashManager()
{
	uint64_t data[3]={0};
	stFaultErrCode_t RxstFaultCode;
	switch(flashState)
	{
	 case stateFlash_IDLE:

		 break;
	 case stateFlash_READ:
		 //read from flash
		 //flashread(, uint32_t noofbytestoread, uint64_t data[]);

		 flashState  = stateFlash_IDLE;
		 break;
	 case stateFlash_WRITE:

		// flashwrite(0x8020004,(uint64_t *)&stFaultCode.error_code ,4);
		// flashwrite(0x8020000,&data ,4);

		 //flashwrite(startaddr+stFaultCode.error_code*FAULTADDROFFSET,(uint64_t *)&stFaultCode ,24);
		 //flashread(startaddr+stFaultCode.error_code*FAULTADDROFFSET,FAULTADDROFFSET , data);

		 RxstFaultCode.error_code=(uint16_t)data[0];
		 RxstFaultCode.err_occurrance=(uint8_t)(data[0]>>16);
		 RxstFaultCode.err_counter=(uint16_t)(data[0]>>24);

		 RxstFaultCode.stFaulttimeStamp.min=(uint8_t)(data[0]>>40);
		 RxstFaultCode.stFaulttimeStamp.hr=(uint8_t)data[1];
		 RxstFaultCode.stFaulttimeStamp.date=(uint8_t)(data[1]>>8);
		 RxstFaultCode.stFaulttimeStamp.month=(uint8_t)(data[1]>>16);
		 RxstFaultCode.stFaulttimeStamp.year=(uint8_t)(data[1]>>32);

		 flashState  = stateFlash_IDLE;
		 break;

	 default:
		 break;
	}
}



#define CRC_SEED 0xFFFFFFFF



//CRC

uint32_t result_CRC;

union u_combine{
uint8_t bval[4];
uint32_t wval;
}u_combine_bytes;




uint32_t crc32_table_flash[] = {0x00000000,0x04C11DB7,0x09823B6E,0x0D4326D9,
             0x130476DC,0x17C56B6B,0x1A864DB2,0x1E475005,
             0x2608EDB8,0x22C9F00F,0x2F8AD6D6,0x2B4BCB61,
             0x350C9B64,0x31CD86D3,0x3C8EA00A,0x384FBDBD};



static uint32_t crc_calc_word(uint32_t crc, uint32_t data_word )
{
	int i;
     crc = crc ^ data_word;
     for(i = 0; i < 8; i++)
     {
         crc = (crc << 4) ^ crc32_table_flash[crc >> 28];
         crc = crc & 0xFFFFFFFF;
     }
    return crc;
}




uint32_t calculate_crc_flash(uint32_t crc_accum, uint8_t *data_blk_ptr, uint32_t data_blk_size)
{
    uint32_t word_count;
    uint32_t i;
    int j;
    word_count = (int)(data_blk_size / 4);
    for(i= 0; i<word_count; i++)
    {
        for(j = 0; j < 4; j++)
        {
           u_combine_bytes.bval[j] =  *data_blk_ptr++;
        }
        crc_accum = crc_calc_word(crc_accum, u_combine_bytes.wval);
    }
    return crc_accum;

}




uint32_t calc_sw_crc(uint32_t A_Adress, uint32_t Check_Size,uint32_t CRC_Adress)
{
    uint32_t crc_result;
    uint32_t * p_build_time_crc = (uint32_t *)(CRC_Adress);



   crc_result = calculate_crc_flash (CRC_SEED, (uint8_t *)A_Adress, Check_Size);



   if (*p_build_time_crc == crc_result)
    {
       return 1;
    }
    else
    {
       return 0;
    }
   //return crc_result;
}


uint8_t Verify_Data_Flash(void)
{
	uint32_t CRC_Adress_Val;
	CRC_Adress_Val = (DATAFLASH_ADDRESS+sizeof(DataFlashValues)-4);
	if(calc_sw_crc(DATAFLASH_ADDRESS,(sizeof(DataFlashValues)-4),CRC_Adress_Val)==1)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}


void Update_Data_FLash_CRC(void)
{
	//uint32_t CRC_Result;

	DataFlashValues.data_CRC = calculate_crc_flash(CRC_SEED, &DataFlashValues, (sizeof(DataFlashValues)-4));

	//flashwrite(DATACRC_ADDRESS,(uint64_t)&CRC_Result, 8);
}


//Call this function every 1 hour, Whenever shutdown is initiated, and when alert is recevied from BMS
void SaveData(void)
{
	Update_Data_FLash_CRC();
	flashwrite(DATAFLASH_ADDRESS,(uint64_t)&DataFlashValues, sizeof(DataFlashValues));


}

uint8_t GetSavedData(void)
{
	if(Verify_Data_Flash()==1)
	{
		memcpy((uint32_t *)(&DataFlashValues),(uint32_t *)DATAFLASH_ADDRESS,sizeof(DataFlashValues));
		return 1;
	}
	else
	{

	    DataFlashValues.Calibfactors.Calib_Discharge.offset=0;
		DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor1=10000u;
		DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor2=10000u;
		DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor3=10000u;
		DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor4=10000u;
		DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor5=10000u;
		DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor6=10000u;
		DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor7=10000u;
		DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor8=10000u;
		return 0;
	}
}


