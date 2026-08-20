//#include "r_cg_macrodriver.h"
#include "includes.h"

uint8_t GetRandomSeed(uint8_t KeyLength,uint8_t *SeedData);
uint8_t DecryptKey(uint8_t *ReceivedKey,uint8_t KeyLength,uint8_t *PlainText);
