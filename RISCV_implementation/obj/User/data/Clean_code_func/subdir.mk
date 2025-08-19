################################################################################
# MRS Version: 1.9.2
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/data/Clean_code_func/scrolling.c 

OBJS += \
./User/data/Clean_code_func/scrolling.o 

C_DEPS += \
./User/data/Clean_code_func/scrolling.d 


# Each subdirectory must supply rules for building sources it contributes
User/data/Clean_code_func/%.o: ../User/data/Clean_code_func/%.c
	@	@	riscv-none-embed-gcc -march=rv32ecxw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -I"C:\Users\azati\OneDrive\Desktop\Game_RISCV - Copy\Core" -I"C:\Users\azati\OneDrive\Desktop\Game_RISCV - Copy\User" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@	@

