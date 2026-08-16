################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/LCD.c \
../src/Menu.c \
../src/global.c \
../src/main.c \
../src/syscalls.c \
../src/system_stm32f4xx.c \
../src/teclado.c 

OBJS += \
./src/LCD.o \
./src/Menu.o \
./src/global.o \
./src/main.o \
./src/syscalls.o \
./src/system_stm32f4xx.o \
./src/teclado.o 

C_DEPS += \
./src/LCD.d \
./src/Menu.d \
./src/global.d \
./src/main.d \
./src/syscalls.d \
./src/system_stm32f4xx.d \
./src/teclado.d 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: MCU GCC Compiler'
	@echo $(PWD)
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -DSTM32 -DSTM32F4 -DSTM32F401VETx -DDEBUG -DSTM32F401xx -DUSE_STDPERIPH_DRIVER -I"C:/Users/2002b/workspace/TP3_2026_TD2/StdPeriph_Driver/inc" -I"C:/Users/2002b/workspace/TP3_2026_TD2/inc" -I"C:/Users/2002b/workspace/TP3_2026_TD2/CMSIS/device" -I"C:/Users/2002b/workspace/TP3_2026_TD2/CMSIS/core" -O0 -g3 -Wall -fmessage-length=0 -ffunction-sections -c -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


