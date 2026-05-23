################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/ADC_Sense/ADC_Source.c 

OBJS += \
./Core/Src/ADC_Sense/ADC_Source.o 

C_DEPS += \
./Core/Src/ADC_Sense/ADC_Source.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/ADC_Sense/%.o Core/Src/ADC_Sense/%.su Core/Src/ADC_Sense/%.cyclo: ../Core/Src/ADC_Sense/%.c Core/Src/ADC_Sense/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_FULL_LL_DRIVER -DUSE_HAL_DRIVER -DSTM32G474xx -c -I../Core/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G4xx/Include -I../Drivers/CMSIS/Include -I../Core/Src/PWM_Genaration -I../Core/Src/Delays -I../Core/Src/ADC_Sense -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-ADC_Sense

clean-Core-2f-Src-2f-ADC_Sense:
	-$(RM) ./Core/Src/ADC_Sense/ADC_Source.cyclo ./Core/Src/ADC_Sense/ADC_Source.d ./Core/Src/ADC_Sense/ADC_Source.o ./Core/Src/ADC_Sense/ADC_Source.su

.PHONY: clean-Core-2f-Src-2f-ADC_Sense

