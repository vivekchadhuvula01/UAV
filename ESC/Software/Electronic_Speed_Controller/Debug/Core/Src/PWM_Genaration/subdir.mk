################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/PWM_Genaration/PWM_Source.c 

OBJS += \
./Core/Src/PWM_Genaration/PWM_Source.o 

C_DEPS += \
./Core/Src/PWM_Genaration/PWM_Source.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/PWM_Genaration/%.o Core/Src/PWM_Genaration/%.su Core/Src/PWM_Genaration/%.cyclo: ../Core/Src/PWM_Genaration/%.c Core/Src/PWM_Genaration/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_FULL_LL_DRIVER -DUSE_HAL_DRIVER -DSTM32G474xx -c -I../Core/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G4xx/Include -I../Drivers/CMSIS/Include -I../Core/Src/PWM_Genaration -I../Core/Src/Delays -I../Core/Src/ADC_Sense -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-PWM_Genaration

clean-Core-2f-Src-2f-PWM_Genaration:
	-$(RM) ./Core/Src/PWM_Genaration/PWM_Source.cyclo ./Core/Src/PWM_Genaration/PWM_Source.d ./Core/Src/PWM_Genaration/PWM_Source.o ./Core/Src/PWM_Genaration/PWM_Source.su

.PHONY: clean-Core-2f-Src-2f-PWM_Genaration

