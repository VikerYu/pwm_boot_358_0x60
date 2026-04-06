################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../../../makefile.local

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS_QUOTED += \
"../Sources/LIN_Driver/lowlevel/lin.c" \

C_SRCS += \
../Sources/LIN_Driver/lowlevel/lin.c \

OBJS += \
./Sources/LIN_Driver/lowlevel/lin_c.obj \

OBJS_QUOTED += \
"./Sources/LIN_Driver/lowlevel/lin_c.obj" \

C_DEPS += \
./Sources/LIN_Driver/lowlevel/lin_c.d \

C_DEPS_QUOTED += \
"./Sources/LIN_Driver/lowlevel/lin_c.d" \

OBJS_OS_FORMAT += \
./Sources/LIN_Driver/lowlevel/lin_c.obj \


# Each subdirectory must supply rules for building sources it contributes
Sources/LIN_Driver/lowlevel/lin_c.obj: ../Sources/LIN_Driver/lowlevel/lin.c
	@echo 'Building file: $<'
	@echo 'Executing target #10 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/lowlevel/lin.args" -o "Sources/LIN_Driver/lowlevel/lin_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/lowlevel/%.d: ../Sources/LIN_Driver/lowlevel/%.c
	@echo 'Regenerating dependency file: $@'
	
	@echo ' '


