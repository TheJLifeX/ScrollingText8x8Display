################################################################################
# MRS Version: 1.9.2
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include User/ch32v003fun/inc/subdir.mk
-include User/ch32v003fun/subdir.mk
-include User/subdir.mk
-include Startup/subdir.mk
-include Core/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
Scrolling_8x8.hex \

SECONDARY_LIST += \
Scrolling_8x8.lst \

SECONDARY_SIZE += \
Scrolling_8x8.siz \


# All Target
all: Scrolling_8x8.elf secondary-outputs

# Tool invocations
Scrolling_8x8.elf: $(OBJS) $(USER_OBJS)
	@	@	riscv-none-embed-gcc -march=rv32ecxw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -T "C:\Users\azati\OneDrive\Desktop\Game_RISCV - Copy\Ld\Link.ld" -nostartfiles -Xlinker --gc-sections -Wl,-Map,"Scrolling_8x8.map" --specs=nano.specs --specs=nosys.specs -o "Scrolling_8x8.elf" $(OBJS) $(USER_OBJS) $(LIBS) -lprintf
	@	@
Scrolling_8x8.hex: Scrolling_8x8.elf
	@	riscv-none-embed-objcopy -O ihex "Scrolling_8x8.elf"  "Scrolling_8x8.hex"
	@	@
Scrolling_8x8.lst: Scrolling_8x8.elf
	@	riscv-none-embed-objdump --all-headers --demangle --disassemble -M xw "Scrolling_8x8.elf" > "Scrolling_8x8.lst"
	@	@
Scrolling_8x8.siz: Scrolling_8x8.elf
	@	riscv-none-embed-size --format=berkeley "Scrolling_8x8.elf"
	@	@
# Other Targets
clean:
	-$(RM) $(ASM_UPPER_DEPS)$(OBJS)$(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE)$(ASM_DEPS)$(S_DEPS)$(S_UPPER_DEPS)$(C_DEPS) Scrolling_8x8.elf
	-@
secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets
