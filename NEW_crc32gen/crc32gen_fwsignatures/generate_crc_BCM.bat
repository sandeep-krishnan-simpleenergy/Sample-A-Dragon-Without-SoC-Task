@echo on
cls
REM run from command prompt at C:\crc_tim\tools\crc32gen\src>

REM Current Working directory is ${ProjDirPath}/[Debug, Release]. Move to the Python utilities directory
cd src\

REM Execute the crc32generator. Pass path information as relative directories

REM Back to CWD
REM cd ..\..\..\Debug

python -m SE.SimpleOne.ta_meter.crc32gen -f ..\BCM.bin -o ..\Output\BCM.bin -a 0x0001CFFC -s 118784 -u 0111022233034404





