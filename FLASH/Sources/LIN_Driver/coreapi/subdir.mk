################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../../../makefile.local

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS_QUOTED += \
"../Sources/LIN_Driver/coreapi/lin_common_api.c" \
"../Sources/LIN_Driver/coreapi/lin_common_proto.c" \
"../Sources/LIN_Driver/coreapi/lin_j2602_api.c" \
"../Sources/LIN_Driver/coreapi/lin_j2602_proto.c" \
"../Sources/LIN_Driver/coreapi/lin_lin21_api.c" \
"../Sources/LIN_Driver/coreapi/lin_lin21_proto.c" \

C_SRCS += \
../Sources/LIN_Driver/coreapi/lin_common_api.c \
../Sources/LIN_Driver/coreapi/lin_common_proto.c \
../Sources/LIN_Driver/coreapi/lin_j2602_api.c \
../Sources/LIN_Driver/coreapi/lin_j2602_proto.c \
../Sources/LIN_Driver/coreapi/lin_lin21_api.c \
../Sources/LIN_Driver/coreapi/lin_lin21_proto.c \

OBJS += \
./Sources/LIN_Driver/coreapi/lin_common_api_c.obj \
./Sources/LIN_Driver/coreapi/lin_common_proto_c.obj \
./Sources/LIN_Driver/coreapi/lin_j2602_api_c.obj \
./Sources/LIN_Driver/coreapi/lin_j2602_proto_c.obj \
./Sources/LIN_Driver/coreapi/lin_lin21_api_c.obj \
./Sources/LIN_Driver/coreapi/lin_lin21_proto_c.obj \

OBJS_QUOTED += \
"./Sources/LIN_Driver/coreapi/lin_common_api_c.obj" \
"./Sources/LIN_Driver/coreapi/lin_common_proto_c.obj" \
"./Sources/LIN_Driver/coreapi/lin_j2602_api_c.obj" \
"./Sources/LIN_Driver/coreapi/lin_j2602_proto_c.obj" \
"./Sources/LIN_Driver/coreapi/lin_lin21_api_c.obj" \
"./Sources/LIN_Driver/coreapi/lin_lin21_proto_c.obj" \

C_DEPS += \
./Sources/LIN_Driver/coreapi/lin_common_api_c.d \
./Sources/LIN_Driver/coreapi/lin_common_proto_c.d \
./Sources/LIN_Driver/coreapi/lin_j2602_api_c.d \
./Sources/LIN_Driver/coreapi/lin_j2602_proto_c.d \
./Sources/LIN_Driver/coreapi/lin_lin21_api_c.d \
./Sources/LIN_Driver/coreapi/lin_lin21_proto_c.d \

C_DEPS_QUOTED += \
"./Sources/LIN_Driver/coreapi/lin_common_api_c.d" \
"./Sources/LIN_Driver/coreapi/lin_common_proto_c.d" \
"./Sources/LIN_Driver/coreapi/lin_j2602_api_c.d" \
"./Sources/LIN_Driver/coreapi/lin_j2602_proto_c.d" \
"./Sources/LIN_Driver/coreapi/lin_lin21_api_c.d" \
"./Sources/LIN_Driver/coreapi/lin_lin21_proto_c.d" \

OBJS_OS_FORMAT += \
./Sources/LIN_Driver/coreapi/lin_common_api_c.obj \
./Sources/LIN_Driver/coreapi/lin_common_proto_c.obj \
./Sources/LIN_Driver/coreapi/lin_j2602_api_c.obj \
./Sources/LIN_Driver/coreapi/lin_j2602_proto_c.obj \
./Sources/LIN_Driver/coreapi/lin_lin21_api_c.obj \
./Sources/LIN_Driver/coreapi/lin_lin21_proto_c.obj \


# Each subdirectory must supply rules for building sources it contributes
Sources/LIN_Driver/coreapi/lin_common_api_c.obj: ../Sources/LIN_Driver/coreapi/lin_common_api.c
	@echo 'Building file: $<'
	@echo 'Executing target #12 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/coreapi/lin_common_api.args" -o "Sources/LIN_Driver/coreapi/lin_common_api_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/coreapi/%.d: ../Sources/LIN_Driver/coreapi/%.c
	@echo 'Regenerating dependency file: $@'
	
	@echo ' '

Sources/LIN_Driver/coreapi/lin_common_proto_c.obj: ../Sources/LIN_Driver/coreapi/lin_common_proto.c
	@echo 'Building file: $<'
	@echo 'Executing target #13 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/coreapi/lin_common_proto.args" -o "Sources/LIN_Driver/coreapi/lin_common_proto_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/coreapi/lin_j2602_api_c.obj: ../Sources/LIN_Driver/coreapi/lin_j2602_api.c
	@echo 'Building file: $<'
	@echo 'Executing target #14 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/coreapi/lin_j2602_api.args" -o "Sources/LIN_Driver/coreapi/lin_j2602_api_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/coreapi/lin_j2602_proto_c.obj: ../Sources/LIN_Driver/coreapi/lin_j2602_proto.c
	@echo 'Building file: $<'
	@echo 'Executing target #15 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/coreapi/lin_j2602_proto.args" -o "Sources/LIN_Driver/coreapi/lin_j2602_proto_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/coreapi/lin_lin21_api_c.obj: ../Sources/LIN_Driver/coreapi/lin_lin21_api.c
	@echo 'Building file: $<'
	@echo 'Executing target #16 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/coreapi/lin_lin21_api.args" -o "Sources/LIN_Driver/coreapi/lin_lin21_api_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '

Sources/LIN_Driver/coreapi/lin_lin21_proto_c.obj: ../Sources/LIN_Driver/coreapi/lin_lin21_proto.c
	@echo 'Building file: $<'
	@echo 'Executing target #17 $<'
	@echo 'Invoking: S12Z Compiler'
	"$(S12Z_ToolsDirEnv)/mwccs12lisa" -c @@"Sources/LIN_Driver/coreapi/lin_lin21_proto.args" -o "Sources/LIN_Driver/coreapi/lin_lin21_proto_c.obj" "$<" -MD -gccdep
	@echo 'Finished building: $<'
	@echo ' '


