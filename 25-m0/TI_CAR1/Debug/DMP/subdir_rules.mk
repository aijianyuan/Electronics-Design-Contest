################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
DMP/%.o: ../DMP/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"F:/mspm0/ccs/tools/compiler/ti-cgt-armllvm_4.0.3.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"C:/Users/16262/workspace_ccstheia/TI_CAR1" -I"C:/Users/16262/workspace_ccstheia/TI_CAR1/DMP/Inc" -I"C:/Users/16262/workspace_ccstheia/TI_CAR1/Debug" -I"C:/ti/mspm0_sdk_2_05_01_00/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_05_01_00/source" -I"C:/Users/16262/workspace_ccstheia/TI_CAR1/BSP/Inc" -I"C:/Users/16262/workspace_ccstheia/TI_CAR1/APP/Inc" -I"C:/Users/16262/workspace_ccstheia/TI_CAR1/DMP/Inc" -DMPU6050 -DMOTION_DRIVER_TARGET_MSPM0 -gdwarf-3 -w -MMD -MP -MF"DMP/$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


