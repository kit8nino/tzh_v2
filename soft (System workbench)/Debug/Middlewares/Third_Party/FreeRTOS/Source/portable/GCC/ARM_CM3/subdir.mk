################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3/port.c 

OBJS += \
./Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3/port.o 

C_DEPS += \
./Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3/port.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3/%.o: ../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: MCU GCC Compiler'
	@echo $(PWD)
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -mfloat-abi=soft -DUSE_HAL_DRIVER -DSTM32F103xB -I"D:/work/ׂÿזוכמג/_v2/tzh_v2/Core/Inc" -I"D:/work/ׂÿזוכמג/_v2/tzh_v2/Drivers/STM32F1xx_HAL_Driver/Inc" -I"D:/work/ׂÿזוכמג/_v2/tzh_v2/Drivers/STM32F1xx_HAL_Driver/Inc/Legacy" -I"D:/work/ׂÿזוכמג/_v2/tzh_v2/Middlewares/Third_Party/FreeRTOS/Source/include" -I"D:/work/ׂÿזוכמג/_v2/tzh_v2/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2" -I"D:/work/ׂÿזוכמג/_v2/tzh_v2/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3" -I"D:/work/ׂÿזוכמג/_v2/tzh_v2/Drivers/CMSIS/Device/ST/STM32F1xx/Include" -I"D:/work/ׂÿזוכמג/_v2/tzh_v2/Drivers/CMSIS/Include"  -Og -g3 -Wall -fmessage-length=0 -ffunction-sections -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


