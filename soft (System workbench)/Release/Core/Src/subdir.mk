################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/adc.c \
../Core/Src/dma.c \
../Core/Src/ds18b20.c \
../Core/Src/freertos.c \
../Core/Src/gpio.c \
../Core/Src/lcdlib.c \
../Core/Src/main.c \
../Core/Src/onewire.c \
../Core/Src/rtc.c \
../Core/Src/stm32f1xx_hal_msp.c \
../Core/Src/stm32f1xx_hal_timebase_tim.c \
../Core/Src/stm32f1xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/system_stm32f1xx.c \
../Core/Src/tim.c \
../Core/Src/usart.c 

OBJS += \
./Core/Src/adc.o \
./Core/Src/dma.o \
./Core/Src/ds18b20.o \
./Core/Src/freertos.o \
./Core/Src/gpio.o \
./Core/Src/lcdlib.o \
./Core/Src/main.o \
./Core/Src/onewire.o \
./Core/Src/rtc.o \
./Core/Src/stm32f1xx_hal_msp.o \
./Core/Src/stm32f1xx_hal_timebase_tim.o \
./Core/Src/stm32f1xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/system_stm32f1xx.o \
./Core/Src/tim.o \
./Core/Src/usart.o 

C_DEPS += \
./Core/Src/adc.d \
./Core/Src/dma.d \
./Core/Src/ds18b20.d \
./Core/Src/freertos.d \
./Core/Src/gpio.d \
./Core/Src/lcdlib.d \
./Core/Src/main.d \
./Core/Src/onewire.d \
./Core/Src/rtc.d \
./Core/Src/stm32f1xx_hal_msp.d \
./Core/Src/stm32f1xx_hal_timebase_tim.d \
./Core/Src/stm32f1xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/system_stm32f1xx.d \
./Core/Src/tim.d \
./Core/Src/usart.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o: ../Core/Src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: MCU GCC Compiler'
	@echo $(PWD)
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -mfloat-abi=soft -DUSE_HAL_DRIVER -DSTM32F103xB -I"C:/Users/Lenovo/Documents/tzh_all/tzh_v2/Core/Inc" -I"C:/Users/Lenovo/Documents/tzh_all/tzh_v2/Drivers/STM32F1xx_HAL_Driver/Inc" -I"C:/Users/Lenovo/Documents/tzh_all/tzh_v2/Drivers/STM32F1xx_HAL_Driver/Inc/Legacy" -I"C:/Users/Lenovo/Documents/tzh_all/tzh_v2/Middlewares/Third_Party/FreeRTOS/Source/include" -I"C:/Users/Lenovo/Documents/tzh_all/tzh_v2/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2" -I"C:/Users/Lenovo/Documents/tzh_all/tzh_v2/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM3" -I"C:/Users/Lenovo/Documents/tzh_all/tzh_v2/Drivers/CMSIS/Device/ST/STM32F1xx/Include" -I"C:/Users/Lenovo/Documents/tzh_all/tzh_v2/Drivers/CMSIS/Include"  -Og -g3 -Wall -fmessage-length=0 -ffunction-sections -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


