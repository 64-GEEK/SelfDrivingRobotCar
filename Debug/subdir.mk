################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../App.c \
../DIO_program.c \
../HAZARD_Program.c \
../HORN_Program.c \
../L298_program.c \
../PWM_program.c \
../TIMER_Program.c \
../UART_Program.c \
../Ultrasonic_Program.c 

OBJS += \
./App.o \
./DIO_program.o \
./HAZARD_Program.o \
./HORN_Program.o \
./L298_program.o \
./PWM_program.o \
./TIMER_Program.o \
./UART_Program.o \
./Ultrasonic_Program.o 

C_DEPS += \
./App.d \
./DIO_program.d \
./HAZARD_Program.d \
./HORN_Program.d \
./L298_program.d \
./PWM_program.d \
./TIMER_Program.d \
./UART_Program.d \
./Ultrasonic_Program.d 


# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c
	@echo 'Building file: $<'
	@echo 'Invoking: AVR Compiler'
	avr-gcc -Wall -g2 -gstabs -O0 -fpack-struct -fshort-enums -ffunction-sections -fdata-sections -std=gnu99 -funsigned-char -funsigned-bitfields -mmcu=atmega32 -DF_CPU=8000000UL -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


