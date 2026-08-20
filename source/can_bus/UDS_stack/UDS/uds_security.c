#include "uds_security.h"
#include "user_config.h"

uint8_t GetRandomSeed(uint8_t KeyLength,uint8_t *SeedData)
{
	uint8_t GenSeed[AES_SEED_LEN]={1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
	int i;
	
	for(i=0;i<KeyLength;i++)
	{
		SeedData[i] = GenSeed[i];
	}
	return 1;
}


uint8_t DecryptKey(uint8_t *ReceivedKey,uint8_t KeyLength,uint8_t *PlainText)
{
	int i;
	for(i=0;i<KeyLength;i++)
	{
		PlainText[i] = (ReceivedKey[i]-1);
	}
}