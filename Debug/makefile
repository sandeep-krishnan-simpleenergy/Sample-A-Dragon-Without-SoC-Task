################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include source/wdt/subdir.mk
-include source/sys_config_manager/subdir.mk
-include source/state_machine/subdir.mk
-include source/soc_algo/subdir.mk
-include source/sm_bus/subdir.mk
-include source/protection/subdir.mk
-include source/i2c_bus/subdir.mk
-include source/flash_manager/subdir.mk
-include source/fault_manager/subdir.mk
-include source/diagnostics/subdir.mk
-include source/comm_manager/subdir.mk
-include source/charger\ manager/subdir.mk
-include source/can_bus/UDS_stack/UDS/FIFO/subdir.mk
-include source/can_bus/UDS_stack/UDS/subdir.mk
-include source/can_bus/UDS_stack/TP/subdir.mk
-include source/can_bus/CAN_TX/subdir.mk
-include source/can_bus/subdir.mk
-include source/calib_manager/subdir.mk
-include source/algo/soc_algo/subdir.mk
-include source/adc/subdir.mk
-include source/INTERFACE/SOC/subdir.mk
-include source/FETControls/subdir.mk
-include source/Cycle\ count/subdir.mk
-include source/Application/SOC_Algo/subdir.mk
-include source/Application/Precharge/subdir.mk
-include Middlewares/Third_Party/FreeRTOS/Source/portable/MemMang/subdir.mk
-include Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM33_NTZ/non_secure/subdir.mk
-include Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2/subdir.mk
-include Middlewares/Third_Party/FreeRTOS/Source/subdir.mk
-include Drivers/STM32L5xx_HAL_Driver/Src/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := FW_Singleboard_Fixed
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
FW_Singleboard_Fixed.elf \

MAP_FILES += \
FW_Singleboard_Fixed.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
FW_Singleboard_Fixed.list \

OBJCOPY_HEX += \
FW_Singleboard_Fixed.hex \

OBJCOPY_BIN += \
FW_Singleboard_Fixed.bin \


# All Target
all:
	+@$(MAKE) --no-print-directory main-build && $(MAKE) --no-print-directory post-build

# Main-build Target
main-build: FW_Singleboard_Fixed.elf secondary-outputs

# Tool invocations
FW_Singleboard_Fixed.elf FW_Singleboard_Fixed.map: $(OBJS) $(USER_OBJS) C:\Users\Sandeep\ Krishnan\Documents\BMS\BMSF\SAMPLE\ A\50XBMSF.0101.014\PCHG\ FW\FW_Singleboard_Fixed\STM32L552RETX_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "FW_Singleboard_Fixed.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m33 -T"C:\Users\Sandeep Krishnan\Documents\BMS\BMSF\SAMPLE A\50XBMSF.0101.014\PCHG FW\FW_Singleboard_Fixed\STM32L552RETX_FLASH.ld" --specs=nosys.specs -Wl,-Map="FW_Singleboard_Fixed.map" -Wl,--gc-sections -static --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

FW_Singleboard_Fixed.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "FW_Singleboard_Fixed.list"
	@echo 'Finished building: $@'
	@echo ' '

FW_Singleboard_Fixed.hex: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O ihex $(EXECUTABLES) "FW_Singleboard_Fixed.hex"
	@echo 'Finished building: $@'
	@echo ' '

FW_Singleboard_Fixed.bin: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O binary $(EXECUTABLES) "FW_Singleboard_Fixed.bin"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) FW_Singleboard_Fixed.bin FW_Singleboard_Fixed.elf FW_Singleboard_Fixed.hex FW_Singleboard_Fixed.list FW_Singleboard_Fixed.map default.size.stdout
	-@echo ' '

post-build:
	cmd /c  python "C:/Users/Sandeep Krishnan/Documents/BMS/BMSF/SAMPLE A/50XBMSF.0101.014/PCHG FW/FW_Singleboard_Fixed/new_post_build2.py"
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST) $(OBJCOPY_HEX) $(OBJCOPY_BIN)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified post-build

-include ../makefile.targets
