################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../../../makefile.local

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS_QUOTED += \
"../Sources/LIN_Driver/transport/lin_commontl_api.c" \
"../Sources/LIN_Driver/transport/lin_commontl_proto.c" \
"../Sources/LIN_Driver/transport/lin_j2602tl_api.c" \
"../Sources/LIN_Driver/transport/lin_lin21tl_api.c" \

C_SRCS += \
../Sources/LIN_Driver/transport/lin_commontl_api.c \
../Sources/LIN_Driver/transport/lin_commontl_proto.c \
../Sources/LIN_Driver/transport/lin_j2602tl_api.c \
../Sources/LIN_Driver/transport/lin_lin21tl_api.c \

OBJS += \
./Sources/LIN_Driver/transport/lin_commontl_api_c.obj \
./Sources/LIN_Driver/transport/lin_commontl_proto_c.obj \
./Sources/LIN_Driver/transport/lin_j2602tl_api_c.obj \
./Sources/LIN_Driver/transport/lin_lin21tl_api_c.obj \

OBJS_QUOTED += \
"./Sources/LIN_Driver/transport/lin_commontl_api_c.obj" \
"./Sources/LIN_Driver/transport/lin_commontl_proto_c.obj" \
"./Sources/LIN_Driver/transport/lin_j2602tl_api_c.obj" \
"./Sources/LIN_Driver/transport/lin_lin21tl_api_c.obj" \

C_DEPS += \
./Sources/LIN_Driver/transport/lin_commontl_api_c.d \
./Sources/LIN_Driver/transport/lin_commontl_proto_c.d \
./Sources/LIN_Driver/transport/lin_j2602tl_api_c.d \
./Sources/LIN_Driver/transport/lin_lin21tl_api_c.d \

C_DEPS_QUOTED += \
"./Sources/LIN_Driver/transport/lin_commontl_api_c.d" \
"./Sources/LIN_Driver/transport/lin_commontl_proto_c.d" \
"./Sources/LIN_Driver/transport/lin_j2602tl_api_c.d" \
"./Sources/LIN_Driver/transport/lin_lin21tl_api_c.d" \

OBJS_OS_FORMAT += \
./Sources/LIN_Driver/transport/lin_commontl_api_c.obj \
./Sources/LIN_Driver/transport/lin_commontl_proto_c.obj \
./Sources/LIN_Driver/transport/lin_j2602tl_api_c.obj \
./Sources/LIN_Driver/transport/lin_lin21tl_api_c.obj \


# Each subdirectory must supply rules for building sources it contributes
Sources/LIN_Driver/transport/lin_commontl_api_c.obj: ../Sources/LIN_Driver/transport/lin_commontl_api.c
	@echo 'Building file: $<'
	@echo 'Executing target #6 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/transport/lin_commontl_api.args" -o "Sources/LIN_Driver/transport/lin_commontl_api_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/transport/%.d: ../Sources/LIN_Driver/transport/%.c
	@echo 'Regenerating dependency file: $@'
	
	@echo ' '

Sources/LIN_Driver/transport/lin_commontl_proto_c.obj: ../Sources/LIN_Driver/transport/lin_commontl_proto.c
	@echo 'Building file: $<'
	@echo 'Executing target #7 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/transport/lin_commontl_proto.args" -o "Sources/LIN_Driver/transport/lin_commontl_proto_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/transport/lin_j2602tl_api_c.obj: ../Sources/LIN_Driver/transport/lin_j2602tl_api.c
	@echo 'Building file: $<'
	@echo 'Executing target #8 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/transport/lin_j2602tl_api.args" -o "Sources/LIN_Driver/transport/lin_j2602tl_api_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/transport/lin_lin21tl_api_c.obj: ../Sources/LIN_Driver/transport/lin_lin21tl_api.c
	@echo 'Building file: $<'
	@echo 'Executing target #9 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/transport/lin_lin21tl_api.args" -o "Sources/LIN_Driver/transport/lin_lin21tl_api_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '


