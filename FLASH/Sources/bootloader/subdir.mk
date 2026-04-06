################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../../makefile.local

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS_QUOTED += \
"../Sources/bootloader/CPMU.c" \
"../Sources/bootloader/FTMRZ.c" \
"../Sources/bootloader/Vector.c" \

C_SRCS += \
../Sources/bootloader/CPMU.c \
../Sources/bootloader/FTMRZ.c \
../Sources/bootloader/Vector.c \

OBJS += \
./Sources/bootloader/CPMU_c.obj \
./Sources/bootloader/FTMRZ_c.obj \
./Sources/bootloader/Vector_c.obj \

OBJS_QUOTED += \
"./Sources/bootloader/CPMU_c.obj" \
"./Sources/bootloader/FTMRZ_c.obj" \
"./Sources/bootloader/Vector_c.obj" \

C_DEPS += \
./Sources/bootloader/CPMU_c.d \
./Sources/bootloader/FTMRZ_c.d \
./Sources/bootloader/Vector_c.d \

C_DEPS_QUOTED += \
"./Sources/bootloader/CPMU_c.d" \
"./Sources/bootloader/FTMRZ_c.d" \
"./Sources/bootloader/Vector_c.d" \

OBJS_OS_FORMAT += \
./Sources/bootloader/CPMU_c.obj \
./Sources/bootloader/FTMRZ_c.obj \
./Sources/bootloader/Vector_c.obj \


# Each subdirectory must supply rules for building sources it contributes
Sources/bootloader/CPMU_c.obj: ../Sources/bootloader/CPMU.c
	@echo 'Building file: $<'
	@echo 'Executing target #3 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/bootloader/CPMU.args" -o "Sources/bootloader/CPMU_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/bootloader/%.d: ../Sources/bootloader/%.c
	@echo 'Regenerating dependency file: $@'
	
	@echo ' '

Sources/bootloader/FTMRZ_c.obj: ../Sources/bootloader/FTMRZ.c
	@echo 'Building file: $<'
	@echo 'Executing target #4 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/bootloader/FTMRZ.args" -o "Sources/bootloader/FTMRZ_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/bootloader/Vector_c.obj: ../Sources/bootloader/Vector.c
	@echo 'Building file: $<'
	@echo 'Executing target #5 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/bootloader/Vector.args" -o "Sources/bootloader/Vector_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '


