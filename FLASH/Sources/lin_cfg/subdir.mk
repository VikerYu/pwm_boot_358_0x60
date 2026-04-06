################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../../makefile.local

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS_QUOTED += \
"../Sources/lin_cfg/lin_cfg.c" \

C_SRCS += \
../Sources/lin_cfg/lin_cfg.c \

OBJS += \
./Sources/lin_cfg/lin_cfg_c.obj \

OBJS_QUOTED += \
"./Sources/lin_cfg/lin_cfg_c.obj" \

C_DEPS += \
./Sources/lin_cfg/lin_cfg_c.d \

C_DEPS_QUOTED += \
"./Sources/lin_cfg/lin_cfg_c.d" \

OBJS_OS_FORMAT += \
./Sources/lin_cfg/lin_cfg_c.obj \


# Each subdirectory must supply rules for building sources it contributes
Sources/lin_cfg/lin_cfg_c.obj: ../Sources/lin_cfg/lin_cfg.c
	@echo 'Building file: $<'
	@echo 'Executing target #2 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/lin_cfg/lin_cfg.args" -o "Sources/lin_cfg/lin_cfg_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/lin_cfg/%.d: ../Sources/lin_cfg/%.c
	@echo 'Regenerating dependency file: $@'
	
	@echo ' '


