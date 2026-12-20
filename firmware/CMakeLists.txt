set(ROBOT_DAY01_SOURCE_DIR "${PROJECT_SOURCE_DIR}/exercises/day01_fundamentals"
    CACHE PATH "Existing CubeIDE project directory")
set(day01 "${ROBOT_DAY01_SOURCE_DIR}")
set(hal "${day01}/Drivers/STM32F4xx_HAL_Driver")
set(cmsis "${day01}/Drivers/CMSIS")
set(linker_script "${day01}/STM32F411RETX_FLASH.ld")

set(core_sources gpio main stm32f4xx_hal_msp stm32f4xx_it syscalls sysmem system_stm32f4xx tim usart)
list(TRANSFORM core_sources PREPEND "${day01}/Core/Src/")
list(TRANSFORM core_sources APPEND ".c")
set(hal_sources hal hal_cortex hal_dma hal_dma_ex hal_exti hal_flash hal_flash_ex
    hal_flash_ramfunc hal_gpio hal_pwr hal_pwr_ex hal_rcc hal_rcc_ex hal_tim hal_tim_ex hal_uart)
list(TRANSFORM hal_sources PREPEND "${hal}/Src/stm32f4xx_")
list(TRANSFORM hal_sources APPEND ".c")

add_executable(day01_fundamentals
    ${core_sources} ${hal_sources}
    "${day01}/Core/Startup/startup_stm32f411retx.s"
    "${CMAKE_CURRENT_SOURCE_DIR}/drivers/led/led.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/drivers/motor/motor_driver.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/drivers/encoder/encoder.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/app.cpp"
)
set_target_properties(day01_fundamentals PROPERTIES
    SUFFIX ".elf"
    LINKER_LANGUAGE CXX
    LINK_DEPENDS "${linker_script}"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
target_include_directories(day01_fundamentals PRIVATE
    "${day01}/Core/Inc"
    "${hal}/Inc"
    "${hal}/Inc/Legacy"
    "${cmsis}/Include"
    "${cmsis}/Device/ST/STM32F4xx/Include"
    "${CMAKE_CURRENT_SOURCE_DIR}/drivers/led"
    "${CMAKE_CURRENT_SOURCE_DIR}/drivers/motor"
    "${CMAKE_CURRENT_SOURCE_DIR}/drivers/encoder"
    "${CMAKE_CURRENT_SOURCE_DIR}/app"
)
target_compile_definitions(day01_fundamentals PRIVATE USE_HAL_DRIVER STM32F411xE
    $<$<CONFIG:Debug>:DEBUG>)
set(cpu_flags -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)
target_compile_options(day01_fundamentals PRIVATE
    ${cpu_flags} -ffunction-sections -fdata-sections)
target_link_options(day01_fundamentals PRIVATE
    ${cpu_flags} -static --specs=nano.specs
    "LINKER:-T,${linker_script}" "LINKER:--gc-sections"
    "LINKER:-Map,${CMAKE_BINARY_DIR}/day01_fundamentals.map")
target_link_libraries(day01_fundamentals PRIVATE robot_logic m)

add_custom_command(TARGET day01_fundamentals POST_BUILD
    COMMAND "${CMAKE_OBJCOPY}" -O ihex "$<TARGET_FILE:day01_fundamentals>"
        "${CMAKE_BINARY_DIR}/day01_fundamentals.hex"
    COMMAND "${CMAKE_OBJCOPY}" -O binary "$<TARGET_FILE:day01_fundamentals>"
        "${CMAKE_BINARY_DIR}/day01_fundamentals.bin"
    BYPRODUCTS "${CMAKE_BINARY_DIR}/day01_fundamentals.hex"
        "${CMAKE_BINARY_DIR}/day01_fundamentals.bin"
    VERBATIM)
