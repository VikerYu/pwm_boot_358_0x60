################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../../../../makefile.local

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS_QUOTED += \
"../Sources/LIN_Driver/bsp/SCI/lin_isr.c" \
"../Sources/LIN_Driver/bsp/SCI/lin_lld_sci.c" \
"../Sources/LIN_Driver/bsp/SCI/lin_lld_timesrv.c" \

C_SRCS += \
../Sources/LIN_Driver/bsp/SCI/lin_isr.c \
../Sources/LIN_Driver/bsp/SCI/lin_lld_sci.c \
../Sources/LIN_Driver/bsp/SCI/lin_lld_timesrv.c \

OBJS += \
./Sources/LIN_Driver/bsp/SCI/lin_isr_c.obj \
./Sources/LIN_Driver/bsp/SCI/lin_lld_sci_c.obj \
./Sources/LIN_Driver/bsp/SCI/lin_lld_timesrv_c.obj \

OBJS_QUOTED += \
"./Sources/LIN_Driver/bsp/SCI/lin_isr_c.obj" \
"./Sources/LIN_Driver/bsp/SCI/lin_lld_sci_c.obj" \
"./Sources/LIN_Driver/bsp/SCI/lin_lld_timesrv_c.obj" \

C_DEPS += \
./Sources/LIN_Driver/bsp/SCI/lin_isr_c.d \
./Sources/LIN_Driver/bsp/SCI/lin_lld_sci_c.d \
./Sources/LIN_Driver/bsp/SCI/lin_lld_timesrv_c.d \

C_DEPS_QUOTED += \
"./Sources/LIN_Driver/bsp/SCI/lin_isr_c.d" \
"./Sources/LIN_Driver/bsp/SCI/lin_lld_sci_c.d" \
"./Sources/LIN_Driver/bsp/SCI/lin_lld_timesrv_c.d" \

OBJS_OS_FORMAT += \
./Sources/LIN_Driver/bsp/SCI/lin_isr_c.obj \
./Sources/LIN_Driver/bsp/SCI/lin_lld_sci_c.obj \
./Sources/LIN_Driver/bsp/SCI/lin_lld_timesrv_c.obj \


# Each subdirectory must supply rules for building sources it contributes
Sources/LIN_Driver/bsp/SCI/lin_isr_c.obj: ../Sources/LIN_Driver/bsp/SCI/lin_isr.c
	@echo 'Building file: $<'
	@echo 'Executing target #18 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/bsp/SCI/lin_isr.args" -o "Sources/LIN_Driver/bsp/SCI/lin_isr_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/bsp/SCI/%.d: ../Sources/LIN_Driver/bsp/SCI/%.c
	@echo 'Regenerating dependency file: $@'
	
	@echo ' '

Sources/LIN_Driver/bsp/SCI/lin_lld_sci_c.obj: ../Sources/LIN_Driver/bsp/SCI/lin_lld_sci.c
	@echo 'Building file: $<'
	@echo 'Executing target #19 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/bsp/SCI/lin_lld_sci.args" -o "Sources/LIN_Driver/bsp/SCI/lin_lld_sci_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/bsp/SCI/lin_lld_timesrv_c.obj: ../Sources/LIN_Driver/bsp/SCI/lin_lld_timesrv.c
	@echo 'Building file: $<'
	@echo 'Executing target #20 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/bsp/SCI/lin_lld_timesrv.args" -o "Sources/LIN_Driver/bsp/SCI/lin_lld_timesrv_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '


