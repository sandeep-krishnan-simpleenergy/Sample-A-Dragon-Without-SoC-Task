@echo on
cls
REM run from command prompt at C:\crc_tim\tools\crc32gen\src>

cd srecord\bin

srec_cat ..\..\BMS_Input\BMSF.bin -binary -offset 0x8004000 -o ..\..\Output\BMSF.hex -intel -Line_Length 55

srec_cat ..\..\Output\BMSF.hex -Intel ..\..\BMS_Input\BMSBL.hex -Intel -o ..\..\Output\BMSFCOMB_01.hex -Intel

srec_cat ..\..\BMS_Input\BMSP.bin -binary -offset 0x8004000 -o ..\..\Output\BMSP.hex -intel -Line_Length 55

srec_cat ..\..\Output\BMSP.hex -Intel ..\..\BMS_Input\BMSBL.hex -Intel -o ..\..\Output\BMSPCOMB_01.hex -Intel


