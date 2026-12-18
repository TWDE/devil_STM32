set(FREERTOS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/FreeRTOS-Kernel")

target_sources(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/startup_stm32f103xb.S"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/system_stm32f1xx.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/matrix1088as.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/motor.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/main.c"
    "${FREERTOS_DIR}/tasks.c"
    "${FREERTOS_DIR}/queue.c"
    "${FREERTOS_DIR}/list.c"
    "${FREERTOS_DIR}/timers.c"
    "${FREERTOS_DIR}/event_groups.c"
    "${FREERTOS_DIR}/stream_buffer.c"
    "${FREERTOS_DIR}/portable/GCC/ARM_CM3/port.c"
    "${FREERTOS_DIR}/portable/MemMang/heap_4.c"
)

configure_file("${CMAKE_CURRENT_SOURCE_DIR}/stm32f103c8_flash.ld" "${CMAKE_CURRENT_BINARY_DIR}" COPYONLY)
set_target_properties(${PROJECT_NAME} PROPERTIES LINK_DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/stm32f103c8_flash.ld")
