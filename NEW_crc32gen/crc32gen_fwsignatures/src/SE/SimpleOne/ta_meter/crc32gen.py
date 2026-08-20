#!/usr/local/bin/python2.7
# encoding: utf-8
'''
idex.corken.utils.crc32gen -- shortdesc

idex.corken.utils.crc32gen is a description

It defines classes_and_methods

@deffield    updated: Updated
'''

import sys
import os

import SE.SimpleOne.bin_image.binary_reader as binary_reader
import SE.SimpleOne.bin_image.binary_writer as binary_writer
import SE.SimpleOne.error_detect.crc_generator as crc_generator
import SE.SimpleOne.error_detect.crc_errorlevel as crc_errorlevel

from argparse import ArgumentParser
from argparse import RawDescriptionHelpFormatter

#FwSignature = b'\x01\x11\x02\x22\x33\x03\x44\x04'

__all__ = []
__version__ = 0.1
__date__ = '2020-02-19'
__updated__ = '2023-09-27'

DEBUG = 1
TESTRUN = 0
PROFILE = 0

class CLIError(Exception):
    '''Generic exception to raise and log different fatal errors.'''
    def __init__(self, msg):
        super(CLIError).__init__(type(self))
        self.msg = "E: %s" % msg
    def __str__(self):
        return self.msg
    def __unicode__(self):
        return self.msg
'''
    @brief main - called from the application entry point.
    Description:
        Parses command line parameters then calculates the command line parameters
        based on provided data. 
    Parameters:
    @param    -V, --version          prints out version and usage information
    @param    -f, --firmwareimage    Input filename parameter. Assumed to be the full path
    @param    -o, --outputimage      Output filename parameter. Assumed to be the full path
    @param    -s, --size             Size Full image size used for CRC calculation and output file.
    @param    -a, --headeraddress    Full address of the header. (offset calculated from 0x08000000)
    @param    -u, --signature        Signature of different files
'''
def main(argv=None): # IGNORE:C0111
    '''Command line options.'''
    return_value = crc_errorlevel.error.SUCCESS
    if argv is None:
        argv = sys.argv
    else:
        sys.argv.extend(argv)

    program_name = os.path.basename(sys.argv[0])
    program_version = "v%s" % __version__
    program_build_date = str(__updated__)
    program_version_message = '%%(prog)s %s (%s)' % (program_version, program_build_date)
    program_shortdesc = __import__('__main__').__doc__.split("\n")[1]
    program_license = '''%s

  Created by tgack on %s.
  Copyright 2020 Corken. All rights reserved.

  Licensed under the Apache License 2.0
  http://www.apache.org/licenses/LICENSE-2.0

  Distributed on an "AS IS" basis without warranties
  or conditions of any kind, either express or implied.

USAGE
''' % (program_shortdesc, str(__date__))

    '''
        APPLICATION STARTS HERE
    '''
    try:
        # Setup argument parser
        parser = ArgumentParser(description=program_license, formatter_class=RawDescriptionHelpFormatter)
        parser.add_argument('-V', '--version', action='version', version=program_version_message)
        parser.add_argument('-f', '--firmwareimage', dest="firmwareimage", required=True)
        parser.add_argument('-o', '--outputimage', dest='outputimage', required=True)
        parser.add_argument('-s', '--size', dest='outputlength', required=True)
        parser.add_argument('-a', '--headeraddress', dest="headeraddress", required=True)
        # added signature as argument
        parser.add_argument('-u', '--signature', dest='signature', required=True)

        # Process arguments
        args = parser.parse_args()

        # Format command line arguments
        input_file = args.firmwareimage
        output_file = args.outputimage
        output_length = int(args.outputlength)

        # parsing the value of signature
        FwSignature = args.signature
        print(FwSignature)

        # Input hexadecimal string
        hex_string = FwSignature

        # Convert the hexadecimal string to a list of integers
        hex_list = [int(hex_string[i:i + 2], 16) for i in range(0, len(hex_string), 2)]

        # Print the resulting list
        print(hex_list)
        
        # Calculate the header offset from the begxinning of the binary image
        index_offset = int(args.headeraddress, base=16) - 0x00000000
        
        if 0 == (output_length % 4):        
            # Output information to the user.
            print(f'Firmware Image (in) : {input_file}')
            print(f'Firmware Image (out): {output_file}')
            print(f'Header Address      : {args.headeraddress}')
            print(f'Header Offset Index : 0x{index_offset:04X} ({index_offset})')

            # print signature
            print(f'Signature           : {args.signature}')
            
            # Read the binary image file into a fixed length byte array
            # array should be pre-filled with FFh values.
            reader = binary_reader.reader(input_file, output_length)
          
            # If the read succeeds, is_data_valid returns a True value
            if reader.is_data_valid():
                
                # Get a local copy of the binary data and completely remove the CRC header byte field
                binary_buffer = reader.get_data()
                for i in range(8):
                    # commenting this as siganture will be passed as an argument
                    # binary_buffer[index_offset-(i+1)] = FwSignature[i]
                    binary_buffer[index_offset - (i + 1)] = hex_list[i]

                # Remove 4 bytes of data from the header. This
                # is an easy way to prevent the CRC section of the
                # header from getting included in the CRC calculation
                check_crc = int(binary_buffer.pop(index_offset)) * 0x00000001 
                check_crc = check_crc + int(binary_buffer.pop(index_offset)) * 0x00000100
                check_crc = check_crc + int(binary_buffer.pop(index_offset)) * 0x00010000
                check_crc = check_crc + int(binary_buffer.pop(index_offset)) * 0x01000000
                
                #check_crc == 0xFFFFFFFF

                # Verify CRC Header pattern before calculating CRC
                if check_crc == 0xFFFFFFFF:
                    # Generate and print a CRC32 value for the firmware image
                    crc32 = crc_generator.crc_generator()
                    crc = crc32.crc32(binary_buffer)
                    print(f'CRC32 Value         : 0x{crc:X}')
                    
                    # Convert integer to byte array in reverse order to make 
                    # insertion into the image easier 
                    crc_bytes = crc.to_bytes(4, byteorder='big')
                    
                    # Insert the CRC into the binary image
                    for x in crc_bytes:
                        binary_buffer.insert(index_offset, x)
                    
                    # Write the binary image out to the specified file    
                    writer = binary_writer.writer()
                    writer.write_data(binary_buffer, output_file)
                    
                    
                
                    print(f'Success             : Checksum added in {output_file} header.')
                else:
                    return_value = crc_errorlevel.error.UNEXPECTED_BLOCK_INIT_VALUE
                    print(f'Error               : Format error in file {input_file}')
                
            else:
                # Input file not found error
                print(f'Error                  : Unable to open/read file {input_file}')
                return_value = crc_errorlevel.error.FILE_NOT_FOUND
        else:
            print(f'Error                  : Invalid buffer length parameter {output_length}')
            return_value = crc_errorlevel.error.INVALID_BUFFERLEN_PARAM
            
        return return_value
    except KeyboardInterrupt:
        ### handle keyboard interrupt ###
        return crc_errorlevel.error.UNKOWN_EXCEPTION
    except Exception as e:
        if DEBUG or TESTRUN:
            raise(e)
        indent = len(program_name) * " "
        sys.stderr.write(program_name + ": " + repr(e) + "\n")
        sys.stderr.write(indent + "  for help use --help")
        return crc_errorlevel.error.UNKOWN_EXCEPTION

'''
    Application entry point
'''
if __name__ == "__main__":
    if DEBUG:
#         sys.argv.append("-h")
#         sys.argv.append("-v")
#         sys.argv.append("-r")
        pass
    if TESTRUN:
        import doctest
        doctest.testmod()
    if PROFILE:
        
        import cProfile
        import pstats
        profile_filename = 'idex.coriolis.utils.crc32gen_profile.txt'
        cProfile.run('main()', profile_filename)
        statsfile = open("profile_stats.txt", "wb")
        p = pstats.Stats(profile_filename, stream=statsfile)
        stats = p.strip_dirs().sort_stats('cumulative')
        stats.print_stats()
        statsfile.close()
        
        sys.exit(0)
    sys.exit(main())