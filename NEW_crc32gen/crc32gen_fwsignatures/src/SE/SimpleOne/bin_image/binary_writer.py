'''
Created on Feb 21, 2020


'''


class writer(object):
    '''
    classdocs
    '''
    
    '''
        @brief writer Class Constructor
    '''
    def __init__(self):
        '''
        Constructor
        '''
    '''
        @brief writes a byte array out to a binary file
        @param out_data contains the byte array to be written to file
        @param filenam contains the full path spec of the output file
    '''
    def write_data(self, out_data, filename):
        if(len(out_data) > 0):
            self.__file = open(filename, "wb")
            self.__file.write(out_data)
            self.__file.close()
            
        