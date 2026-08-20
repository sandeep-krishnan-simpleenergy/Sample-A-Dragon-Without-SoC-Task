################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../source/can_bus/UDS_stack/TP/TP.c \
../source/can_bus/UDS_stack/TP/TP_Cfg.c \
../source/can_bus/UDS_stack/TP/can_tp.c \
../source/can_bus/UDS_stack/TP/can_tp_cfg.c 

OBJS += \
./source/can_bus/UDS_stack/TP/TP.o \
./source/can_bus/UDS_stack/TP/TP_Cfg.o \
./source/can_bus/UDS_stack/TP/can_tp.o \
./source/can_bus/UDS_stack/TP/can_tp_cfg.o 

C_DEPS += \
./source/can_bus/UDS_stack/TP/TP.d \
./source/can_bus/UDS_stack/TP/TP_Cfg.d \
./source/can_bus/UDS_stack/TP/can_tp.d \
./source/can_bus/UDS_stack/TP/can_tp_cfg.d 


# Each subdirectory must supply rules for building sources it contributes
source/can_bus/UDS_stack/TP/%.o source/can_bus/UDS_stack/TP/%.su source/can_bus/UDS_stack/TP/%.cyclo: ../source/can_bus/UDS_stack/TP/%.c source/can_bus/UDS_stack/TP/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32L552xx -c -I../Core/Inc -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/Master Config" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/Application/Precharge" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/Application/SOC_Algo" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/INTERFACE/SOC" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/INTERFACE/SOC" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/algo/soc_algo" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/can_bus/CAN_TX" -I../Drivers/STM32L5xx_HAL_Driver/Inc -I../Drivers/STM32L5xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32L5xx/Include -I../Drivers/CMSIS/Include -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM33_NTZ/non_secure -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/adc" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/FETControls" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/diagnostics" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/charger manager" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/flash_manager" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/sm_bus" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/soc_algo" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/Cycle count" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/state_machine" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/i2c_bus" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/fault_manager" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/calib_manager" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/comm_manager" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/configurations" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/sys_config_manager" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/can_bus" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/protection" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/can_bus/UDS_stack" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/can_bus/UDS_stack/TP" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/can_bus/UDS_stack/UDS" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/can_bus/UDS_stack/UDS/FIFO" -I"C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/source/wdt" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-source-2f-can_bus-2f-UDS_stack-2f-TP

clean-source-2f-can_bus-2f-UDS_stack-2f-TP:
	-$(RM) ./source/can_bus/UDS_stack/TP/TP.cyclo ./source/can_bus/UDS_stack/TP/TP.d ./source/can_bus/UDS_stack/TP/TP.o ./source/can_bus/UDS_stack/TP/TP.su ./source/can_bus/UDS_stack/TP/TP_Cfg.cyclo ./source/can_bus/UDS_stack/TP/TP_Cfg.d ./source/can_bus/UDS_stack/TP/TP_Cfg.o ./source/can_bus/UDS_stack/TP/TP_Cfg.su ./source/can_bus/UDS_stack/TP/can_tp.cyclo ./source/can_bus/UDS_stack/TP/can_tp.d ./source/can_bus/UDS_stack/TP/can_tp.o ./source/can_bus/UDS_stack/TP/can_tp.su ./source/can_bus/UDS_stack/TP/can_tp_cfg.cyclo ./source/can_bus/UDS_stack/TP/can_tp_cfg.d ./source/can_bus/UDS_stack/TP/can_tp_cfg.o ./source/can_bus/UDS_stack/TP/can_tp_cfg.su

.PHONY: clean-source-2f-can_bus-2f-UDS_stack-2f-TP

