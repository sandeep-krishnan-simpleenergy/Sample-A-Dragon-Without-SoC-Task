'''
Created on Feb 21, 2020
Reads the contents of a binary file into a fixed length byte array. 
The byte array will be filled with FFh.

'''
import os

class reader(object):
    '''
    classdocs
    '''
    
    '''
        @brief reader Class Constructor
        
        If the file exists, it's size is lesss than or equal to buffer_length
        and is succesfully read into the fixed byte array the constructor will 
        set the __data_is_valid attribute to True
        
        @param filename - Full path of the file to read into the bytearray object
        @param buffer_length - Size in bytes of the buffer
        
        
        @return None
        
    '''
    def __init__(self, filename, buffer_length):
        '''
        Constructor
        '''
        self.__data_is_valid = False
        if os.path.exists(filename):
            self.__data = bytearray([0xFF] * buffer_length)
            file_len = self.__get_file_size(filename)
            array_len = len(self.__data)
            if file_len <= array_len:
                self.__file = open(filename, "rb")
                self.__file.readinto(self.__data)
                self.__file.close()
                self.__data_is_valid = True
        
    '''
        @brief Return True or False indication of the validity of the __data attribute
        @return Value of __data_is_valid attribute
    '''    
    def is_data_valid(self):
        return self.__data_is_valid
    
    '''
        @brief Return a reference to the __data byte array object.
        @return __data attribute as a bytearray
    '''
    def get_data(self):
        return self.__data
    
    '''
        @brief Return the size of the specified file
        @parameter filename is the full path to the file to get infor on
        @return size of the named file in bytes
    '''
    def __get_file_size(self, filename):
        statinfo = os.stat(filename)
        return statinfo.st_size
     
    
    
