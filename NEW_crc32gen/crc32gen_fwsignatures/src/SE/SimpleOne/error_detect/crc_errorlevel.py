'''
Created on Feb 26, 2020
@brief Define exit code error levels for batch automation

'''
from enum import Enum

class error(Enum):
    SUCCESS = 0
    FILE_NOT_FOUND = 1
    UNKOWN_EXCEPTION = 2
    UNEXPECTED_BLOCK_INIT_VALUE = 3
    INVALID_BUFFERLEN_PARAM = 4
    