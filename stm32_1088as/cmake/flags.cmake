set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".elf")

target_compile_options(${PROJECT_NAME} PUBLIC
    ${CPU_FLAGS}
    $<$<CONFIG:Debug>:
      $<$<COMPILE_LANGUAGE:C>:
        -std=gnu11
        -Wall
        -Wextra
        -Wpedantic
        -Wno-unused-parameter
        -O0
        -g3
        -ffunction-sections
        -fdata-sections
      >
      $<$<COMPILE_LANGUAGE:ASM>:
        -x assembler-with-cpp
      >
    >
    $<$<CONFIG:Release>:
      $<$<COMPILE_LANGUAGE:C>:
        -std=gnu11
        -Wall
        -Wextra
        -Wpedantic
        -Wno-unused-parameter
        -Oz
        -ffunction-sections
        -fdata-sections
      >
      $<$<COMPILE_LANGUAGE:ASM>:
        -x assembler-with-cpp
      >
    >
)

target_include_directories(${PROJECT_NAME} PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Inc"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/FreeRTOS-Kernel/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/FreeRTOS-Kernel/portable/GCC/ARM_CM3"
)

target_compile_definitions(${PROJECT_NAME} PUBLIC
    STM32F103xB
    $<$<CONFIG:Debug>:DEBUG>
)

target_link_options(${PROJECT_NAME} PUBLIC
    ${CPU_FLAGS}
    -T${CMAKE_CURRENT_BINARY_DIR}/stm32f103c8_flash.ld
    -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.map
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    -Wl,-z,max-page-size=8
    -lc
    -lm
)
