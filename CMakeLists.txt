cmake_minimum_required(VERSION 3.13)

# Inicializa o SDK (ajuste o caminho se necessário ou use a var de ambiente PICO_SDK_PATH)
include(pico_sdk_import.cmake)

project(freeRTOS_blink C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

# Define o caminho do FreeRTOS
set(FREERTOS_KERNEL_PATH ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS-Kernel)

# Cria o executável
add_executable(meu_projeto src/main.c)

# Habilita a saída via USB (CDC)
pico_enable_stdio_usb(meu_projeto 1)
pico_enable_stdio_uart(meu_projeto 0)

# Inclui diretórios do FreeRTOS
target_include_directories(meu_projeto PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src  # Necessário para achar o FreeRTOSConfig.h
    ${CMAKE_CURRENT_SOURCE_DIR}/inc  # Necessário para achar seus .h
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${FREERTOS_KERNEL_PATH}/include
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2040/include 
)

# Compila os arquivos fonte do FreeRTOS necessários
target_sources(meu_projeto PRIVATE
    ${FREERTOS_KERNEL_PATH}/tasks.c
    ${FREERTOS_KERNEL_PATH}/list.c
    ${FREERTOS_KERNEL_PATH}/queue.c
    ${FREERTOS_KERNEL_PATH}/timers.c
    ${FREERTOS_KERNEL_PATH}/event_groups.c
    ${FREERTOS_KERNEL_PATH}/stream_buffer.c
    ${FREERTOS_KERNEL_PATH}/portable/MemMang/heap_4.c
    # O Port específico do RP2040 (Importante!)
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2040/port.c
)

# Links finais
target_link_libraries(meu_projeto 
    pico_stdlib
    pico_multicore
    hardware_gpio
    hardware_exception  
    hardware_irq        
    hardware_sync
    hardware_structs
)

pico_add_extra_outputs(meu_projeto)