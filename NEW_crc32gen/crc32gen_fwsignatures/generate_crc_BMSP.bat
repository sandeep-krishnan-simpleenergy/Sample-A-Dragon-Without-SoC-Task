@echo on
cls
REM run from command prompt at C:\crc_tim\tools\crc32gen\src>

REM Current Working directory is ${ProjDirPath}/[Debug, Release]. Move to the Python utilities directory
cd src\

REM Execute the crc32generator. Pass path information as relative directories

REM Back to CWD
REM cd ..\..\..\Debug



python -m SE.SimpleOne.ta_meter.crc32gen -f ..\BMSP.bin -o ..\Output\BMSP.bin -a 0x00039FFC -s 237568 -u 0111022233034404



