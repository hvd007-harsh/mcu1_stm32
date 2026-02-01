################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (10.3-2021.10)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../drivers/src/stm32f401xx_i2c.c \
../drivers/src/stm32f401xx_rcc.c \
../drivers/src/stm32f407xx.c \
../drivers/src/stm32fr01xx_spi.c \
../drivers/src/stm32fr01xx_uart.c 

OBJS += \
./drivers/src/stm32f401xx_i2c.o \
./drivers/src/stm32f401xx_rcc.o \
./drivers/src/stm32f407xx.o \
./drivers/src/stm32fr01xx_spi.o \
./drivers/src/stm32fr01xx_uart.o 

C_DEPS += \
./drivers/src/stm32f401xx_i2c.d \
./drivers/src/stm32f401xx_rcc.d \
./drivers/src/stm32f407xx.d \
./drivers/src/stm32fr01xx_spi.d \
./drivers/src/stm32fr01xx_uart.d 


# Each subdirectory must supply rules for building sources it contributes
drivers/src/%.o drivers/src/%.su: ../drivers/src/%.c drivers/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DNUCLEO_F401RE -DSTM32 -DSTM32F401RETx -DSTM32F4 -c -I../Inc -I"D:/EMBEDDED/MCU1/stm32f4xx_drivers/drivers/inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-drivers-2f-src

clean-drivers-2f-src:
	-$(RM) ./drivers/src/stm32f401xx_i2c.d ./drivers/src/stm32f401xx_i2c.o ./drivers/src/stm32f401xx_i2c.su ./drivers/src/stm32f401xx_rcc.d ./drivers/src/stm32f401xx_rcc.o ./drivers/src/stm32f401xx_rcc.su ./drivers/src/stm32f407xx.d ./drivers/src/stm32f407xx.o ./drivers/src/stm32f407xx.su ./drivers/src/stm32fr01xx_spi.d ./drivers/src/stm32fr01xx_spi.o ./drivers/src/stm32fr01xx_spi.su ./drivers/src/stm32fr01xx_uart.d ./drivers/src/stm32fr01xx_uart.o ./drivers/src/stm32fr01xx_uart.su

.PHONY: clean-drivers-2f-src

