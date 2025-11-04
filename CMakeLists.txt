cmake_minimum_required(VERSION 3.16)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CROSS_PREFIX arm-none-eabi)
set(CMAKE_C_COMPILER   ${CROSS_PREFIX}-gcc)
set(CMAKE_CXX_COMPILER   ${CROSS_PREFIX}-g++)
set(CMAKE_ASM_COMPILER ${CROSS_PREFIX}-gcc)
set(CMAKE_OBJCOPY      ${CROSS_PREFIX}-objcopy)
set(CMAKE_SIZE         ${CROSS_PREFIX}-size)

project(app C ASM)

add_executable(${PROJECT_NAME}.elf)

set(ARCH_FLAGS
		-mcpu=cortex-m7
		-mthumb
		-mfloat-abi=soft
)

target_sources(${PROJECT_NAME}.elf PRIVATE
		Core/Source/system_MIMXRT1052.c
		Core/Source/startup_MIMXRT1052.s
		Core/Source/syscalls.c
		Core/Source/main.c
		Core/Source/fsl_flexspi_nor_boot.c
		Core/Source/board_init.c
		drivers/Source/fsl_adc_etc.c
		drivers/Source/fsl_adc.c
		drivers/Source/fsl_aipstz.c
		drivers/Source/fsl_aoi.c
		drivers/Source/fsl_bee.c
		drivers/Source/fsl_cache.c
		drivers/Source/fsl_clock.c
		drivers/Source/fsl_cmp.c
		drivers/Source/fsl_common_arm.c
		drivers/Source/fsl_common.c
		drivers/Source/fsl_csi.c
		drivers/Source/fsl_dcdc.c
		drivers/Source/fsl_dcp.c
		drivers/Source/fsl_dmamux.c
		drivers/Source/fsl_edma.c
		drivers/Source/fsl_elcdif.c
		drivers/Source/fsl_enc.c
		drivers/Source/fsl_enet.c
		drivers/Source/fsl_ewm.c
		drivers/Source/fsl_flexcan_edma.c
		drivers/Source/fsl_flexcan.c
		drivers/Source/fsl_flexio_i2c_master.c
		drivers/Source/fsl_flexio_i2s_edma.c
		drivers/Source/fsl_flexio_i2s.c
		drivers/Source/fsl_flexio_spi_edma.c
		drivers/Source/fsl_flexio_spi.c
		drivers/Source/fsl_flexio_uart_edma.c
		drivers/Source/fsl_flexio_uart.c
		drivers/Source/fsl_flexio.c
		drivers/Source/fsl_flexram_allocate.c
		drivers/Source/fsl_flexram.c
		drivers/Source/fsl_flexspi_edma.c
		drivers/Source/fsl_flexspi.c
		drivers/Source/fsl_gpc.c
		drivers/Source/fsl_gpio.c
		drivers/Source/fsl_gpt.c
		drivers/Source/fsl_kpp.c
		drivers/Source/fsl_lpi2c_edma.c
		drivers/Source/fsl_lpi2c.c
		drivers/Source/fsl_lpspi_edma.c
		drivers/Source/fsl_lpspi.c
		drivers/Source/fsl_lpuart_edma.c
		drivers/Source/fsl_lpuart.c
		drivers/Source/fsl_ocotp.c
		drivers/Source/fsl_pit.c
		drivers/Source/fsl_pmu.c
		drivers/Source/fsl_pwm.c
		drivers/Source/fsl_pxp.c
		drivers/Source/fsl_qtmr.c
		drivers/Source/fsl_romapi.c
		drivers/Source/fsl_rtwdog.c
		drivers/Source/fsl_sai_edma.c
		drivers/Source/fsl_sai.c
		drivers/Source/fsl_semc.c
		drivers/Source/fsl_snvs_hp.c
		drivers/Source/fsl_snvs_lp.c
		drivers/Source/fsl_spdif_edma.c
		drivers/Source/fsl_spdif.c
		drivers/Source/fsl_src.c
		drivers/Source/fsl_tempmon.c
		drivers/Source/fsl_trng.c
		drivers/Source/fsl_tsc.c
		drivers/Source/fsl_usdhc.c
		drivers/Source/fsl_wdog.c
		drivers/Source/fsl_xbara.c
		drivers/Source/fsl_xbarb.c
)

target_include_directories(${PROJECT_NAME}.elf PRIVATE
		${CMAKE_SOURCE_DIR}/Core/Include
		${CMAKE_SOURCE_DIR}/Core/Include/CMSIS
		${CMAKE_SOURCE_DIR}/devices/MIMXRT1052
		${CMAKE_SOURCE_DIR}/devices/MIMXRT1052/periph
		${CMAKE_SOURCE_DIR}/drivers/Include
)

target_compile_definitions(${PROJECT_NAME}.elf PRIVATE
	-DCPU_MIMXRT1052CVL5B
)

# 7. 编译选项
target_compile_options(${PROJECT_NAME}.elf PRIVATE
		${ARCH_FLAGS}
		-ffreestanding
		-mcpu=cortex-m7
		-mfloat-abi=soft
		-mthumb
		-std=c99
		-Og -g
		-ffunction-sections
		-fdata-sections
		-fsigned-char
		-fmessage-length=0
		-Wall -Wextra -Wconversion -Wpointer-arith -Wshadow -Wlogical-op -Waggregate-return
		-Wfloat-equal -Wmissing-declarations -Wunused -Wuninitialized
		-Wno-format-truncation -Wno-stringop-overflow
		-Wno-missing-declarations
		-Wno-conversion
		-Wno-unused-parameter -Wno-unused-variable
		-Wno-implicit-function-declaration
)

target_link_libraries(${PROJECT_NAME}.elf PRIVATE)

set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/Ld/MIMXRT1052xxxxx_nor.ld)

target_link_options(${PROJECT_NAME}.elf PRIVATE
		${ARCH_FLAGS}
		-T${LINKER_SCRIPT}
		-Wl,--gc-sections
		-Wl,-Map=${PROJECT_NAME}.map
		-Wl,--start-group -lc -lm -lgcc -Wl,--end-group
		-Wl,--no-warn-rwx-segments
		-Wl,--build-id=none
		--specs=nano.specs
		--specs=nosys.specs
)

add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
		COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.hex
		COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.bin
		COMMAND ${CMAKE_SIZE} --format=berkeley $<TARGET_FILE:${PROJECT_NAME}.elf>
		COMMENT "Objcopy & Size"
)
