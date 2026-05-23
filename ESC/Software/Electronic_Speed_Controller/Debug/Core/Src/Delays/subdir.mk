################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/Delays/Delay.c 

OBJS += \
./Core/Src/Delays/Delay.o 

C_DEPS += \
./Core/Src/Delays/Delay.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/Delays/%.o Core/Src/Delays/%.su Core/Src/Delays/%.cyclo: ../Core/Src/Delays/%.c Core/Src/Delays/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_FULL_LL_DRIVER -DUSE_HAL_DRIVER -DSTM32G474xx -c -I../Core/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G4xx/Include -I../Drivers/CMSIS/Include -I../Core/Src/PWM_Genaration -I../Core/Src/Delays -I../Core/Src/ADC_Sense -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-Delays

clean-Core-2f-Src-2f-Delays:
	-$(RM) ./Core/Src/Delays/Delay.cyclo ./Core/Src/Delays/Delay.d ./Core/Src/Delays/Delay.o ./Core/Src/Delays/Delay.su

.PHONY: clean-Core-2f-Src-2f-Delays

