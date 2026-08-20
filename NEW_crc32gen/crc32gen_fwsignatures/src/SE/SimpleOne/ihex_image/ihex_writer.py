'''
Created on Feb 21, 2020


'''

class writer(object):
    '''
    classdocs
    '''


    def __init__(self, params):
        '''
        Constructor
        '''
        self.__extended_linar_address = 0x00000000
        
    '''
        @brief writes a byte array out to a binary file
        @param out_data contains the byte array to be written to file
        @param filenam contains the full path spec of the output file
    '''
    def write_data(self, out_data, filename, baseAddress):   
        pass     