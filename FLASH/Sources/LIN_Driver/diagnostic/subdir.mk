################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../../../makefile.local

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS_QUOTED += \
"../Sources/LIN_Driver/diagnostic/lin_diagnostic_service.c" \

C_SRCS += \
../Sources/LIN_Driver/diagnostic/lin_diagnostic_service.c \

OBJS += \
./Sources/LIN_Driver/diagnostic/lin_diagnostic_service_c.obj \

OBJS_QUOTED += \
"./Sources/LIN_Driver/diagnostic/lin_diagnostic_service_c.obj" \

C_DEPS += \
./Sources/LIN_Driver/diagnostic/lin_diagnostic_service_c.d \

C_DEPS_QUOTED += \
"./Sources/LIN_Driver/diagnostic/lin_diagnostic_service_c.d" \

OBJS_OS_FORMAT += \
./Sources/LIN_Driver/diagnostic/lin_diagnostic_service_c.obj \


# Each subdirectory must supply rules for building sources it contributes
Sources/LIN_Driver/diagnostic/lin_diagnostic_service_c.obj: ../Sources/LIN_Driver/diagnostic/lin_diagnostic_service.c
	@echo 'Building file: $<'
	@echo 'Executing target #11 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/diagnostic/lin_diagnostic_service.args" -o "Sources/LIN_Driver/diagnostic/lin_diagnostic_service_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/diagnostic/%.d: ../Sources/LIN_Driver/diagnostic/%.c
	@echo 'Regenerating dependency file: $@'
	
	@echo ' '


