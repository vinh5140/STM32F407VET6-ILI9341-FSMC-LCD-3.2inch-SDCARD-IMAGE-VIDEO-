################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Library/Lcd/Src/font12.c \
../Library/Lcd/Src/font16.c \
../Library/Lcd/Src/font20.c \
../Library/Lcd/Src/font24.c \
../Library/Lcd/Src/font8.c \
../Library/Lcd/Src/ili9341.c \
../Library/Lcd/Src/lcd_io_fsmc16.c \
../Library/Lcd/Src/stm32_adafruit_lcd.c \
../Library/Lcd/Src/stm32_adafruit_ts.c \
../Library/Lcd/Src/ts_xpt2046.c \
../Library/Lcd/Src/xpt2046.c 

OBJS += \
./Library/Lcd/Src/font12.o \
./Library/Lcd/Src/font16.o \
./Library/Lcd/Src/font20.o \
./Library/Lcd/Src/font24.o \
./Library/Lcd/Src/font8.o \
./Library/Lcd/Src/ili9341.o \
./Library/Lcd/Src/lcd_io_fsmc16.o \
./Library/Lcd/Src/stm32_adafruit_lcd.o \
./Library/Lcd/Src/stm32_adafruit_ts.o \
./Library/Lcd/Src/ts_xpt2046.o \
./Library/Lcd/Src/xpt2046.o 

C_DEPS += \
./Library/Lcd/Src/font12.d \
./Library/Lcd/Src/font16.d \
./Library/Lcd/Src/font20.d \
./Library/Lcd/Src/font24.d \
./Library/Lcd/Src/font8.d \
./Library/Lcd/Src/ili9341.d \
./Library/Lcd/Src/lcd_io_fsmc16.d \
./Library/Lcd/Src/stm32_adafruit_lcd.d \
./Library/Lcd/Src/stm32_adafruit_ts.d \
./Library/Lcd/Src/ts_xpt2046.d \
./Library/Lcd/Src/xpt2046.d 


# Each subdirectory must supply rules for building sources it contributes
Library/Lcd/Src/%.o Library/Lcd/Src/%.su Library/Lcd/Src/%.cyclo: ../Library/Lcd/Src/%.c Library/Lcd/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../FATFS/Target -I../FATFS/App -I../LIBJPEG/App -I../LIBJPEG/Target -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FatFs/src -I../Middlewares/Third_Party/LibJPEG/include -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"D:/Stm32_Project/TFT/Library/Lcd/Inc" -I"D:/Stm32_Project/TFT/Library/App/Inc" -O3 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Library-2f-Lcd-2f-Src

clean-Library-2f-Lcd-2f-Src:
	-$(RM) ./Library/Lcd/Src/font12.cyclo ./Library/Lcd/Src/font12.d ./Library/Lcd/Src/font12.o ./Library/Lcd/Src/font12.su ./Library/Lcd/Src/font16.cyclo ./Library/Lcd/Src/font16.d ./Library/Lcd/Src/font16.o ./Library/Lcd/Src/font16.su ./Library/Lcd/Src/font20.cyclo ./Library/Lcd/Src/font20.d ./Library/Lcd/Src/font20.o ./Library/Lcd/Src/font20.su ./Library/Lcd/Src/font24.cyclo ./Library/Lcd/Src/font24.d ./Library/Lcd/Src/font24.o ./Library/Lcd/Src/font24.su ./Library/Lcd/Src/font8.cyclo ./Library/Lcd/Src/font8.d ./Library/Lcd/Src/font8.o ./Library/Lcd/Src/font8.su ./Library/Lcd/Src/ili9341.cyclo ./Library/Lcd/Src/ili9341.d ./Library/Lcd/Src/ili9341.o ./Library/Lcd/Src/ili9341.su ./Library/Lcd/Src/lcd_io_fsmc16.cyclo ./Library/Lcd/Src/lcd_io_fsmc16.d ./Library/Lcd/Src/lcd_io_fsmc16.o ./Library/Lcd/Src/lcd_io_fsmc16.su ./Library/Lcd/Src/stm32_adafruit_lcd.cyclo ./Library/Lcd/Src/stm32_adafruit_lcd.d ./Library/Lcd/Src/stm32_adafruit_lcd.o ./Library/Lcd/Src/stm32_adafruit_lcd.su ./Library/Lcd/Src/stm32_adafruit_ts.cyclo ./Library/Lcd/Src/stm32_adafruit_ts.d ./Library/Lcd/Src/stm32_adafruit_ts.o ./Library/Lcd/Src/stm32_adafruit_ts.su ./Library/Lcd/Src/ts_xpt2046.cyclo ./Library/Lcd/Src/ts_xpt2046.d ./Library/Lcd/Src/ts_xpt2046.o ./Library/Lcd/Src/ts_xpt2046.su ./Library/Lcd/Src/xpt2046.cyclo ./Library/Lcd/Src/xpt2046.d ./Library/Lcd/Src/xpt2046.o ./Library/Lcd/Src/xpt2046.su

.PHONY: clean-Library-2f-Lcd-2f-Src

