'''
Created on Feb 26, 2020
@brief Calculates a CRC32 checksum.

1.    //****************************************************************************
2.    //
3.    // STM32TST - CRC32 Computation on the ST Micro STM32 Test Module
4.    // Copyright (C) 2014-2018, All rights reserved
5.    //
6.    // sourcer32@gmail.com
7.    //
8.    //****************************************************************************


@author: ( port from C only, see above. Original code was posted to the stm32 community forum )
'''
import array
import struct


class crc_generator(object):
    '''
    classdocs
    '''

    '''
        @brief CRC generator Class Constructor
        
           Construct the CRC32 table for faster calculation 
        
        @return None
        
    '''    
    def __init__(self):
        '''
        Constructor
        '''
        '''
            Nibble lookup table for polynomial 0x04C11DB7
        '''
        self.__crc32_table = array.array('L', 
            [0x00000000,0x04C11DB7,0x09823B6E,0x0D4326D9,
             0x130476DC,0x17C56B6B,0x1A864DB2,0x1E475005,
             0x2608EDB8,0x22C9F00F,0x2F8AD6D6,0x2B4BCB61,
             0x350C9B64,0x31CD86D3,0x3C8EA00A,0x384FBDBD] )

    '''
        @brief Calculate a CRC using the lookup method
        @return Current CRC32 Value
    '''    
    def crc32_lookup(self, crc, data_word):

        # Apply all 32 bits
        crc = crc ^ data_word
           
        # Assumes: 32 bit reg, masking index to 4-bits
        # 0x04C11DB7 polynomial used in STM32
        for i in range(8):
            i = i
            crc = (crc << 4) ^ self.__crc32_table[crc >> 28]
            crc = crc & 0xFFFFFFFF

        return crc
        
    '''
        @brief Calculate a CRC32 for a bytearray
        @parameter byte_buffer - byte array containing data block 
        @return  CRC32 Value
    '''           
    def crc32(self, byte_buffer):
        crc = 0xFFFFFFFF
        word_count = int(len(byte_buffer) / 4)
          
        for i in range(word_count):
            # Extract 4 bytes from the byte array
            data = byte_buffer[(i * 4):((i * 4)+4)]
               
            # Convert byte array to unsigned long
            value = struct.unpack('<L', data)[0]
               
            # Update the CRC
            crc = self.crc32_lookup(crc, value)

        return crc
    
    