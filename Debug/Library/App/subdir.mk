################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Library/App/app_jpgviewer.c 

OBJS += \
./Library/App/app_jpgviewer.o 

C_DEPS += \
./Library/App/app_jpgviewer.d 


# Each subdirectory must supply rules for building sources it contributes
Library/App/%.o Library/App/%.su Library/App/%.cyclo: ../Library/App/%.c Library/App/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../FATFS/Target -I../FATFS/App -I../LIBJPEG/App -I../LIBJPEG/Target -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FatFs/src -I../Middlewares/Third_Party/LibJPEG/include -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"D:/Stm32_Project/TFT/Library/Lcd/Inc" -O3 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Library-2f-App

clean-Library-2f-App:
	-$(RM) ./Library/App/app_jpgviewer.cyclo ./Library/App/app_jpgviewer.d ./Library/App/app_jpgviewer.o ./Library/App/app_jpgviewer.su

.PHONY: clean-Library-2f-App

