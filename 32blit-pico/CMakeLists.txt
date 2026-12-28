if(TARGET BlitHalPico)
    return()
endif()

# prevent find_package errors in pico_add_uf2_output later
set(PICO_SDK_VERSION_MAJOR ${PICO_SDK_VERSION_MAJOR} PARENT_SCOPE)
set(PICO_SDK_VERSION_MINOR ${PICO_SDK_VERSION_MINOR} PARENT_SCOPE)
set(PICO_SDK_VERSION_REVISION ${PICO_SDK_VERSION_REVISION} PARENT_SCOPE)

add_subdirectory(../32blit-shared ../32blit-shared)

add_library(BlitHalPico INTERFACE)
target_sources(BlitHalPico INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/blit_launch.cpp
    ${CMAKE_CURRENT_LIST_DIR}/display.cpp
    ${CMAKE_CURRENT_LIST_DIR}/file.cpp
    ${CMAKE_CURRENT_LIST_DIR}/framebuffer.cpp
    ${CMAKE_CURRENT_LIST_DIR}/input.cpp
    ${CMAKE_CURRENT_LIST_DIR}/installer.cpp
    ${CMAKE_CURRENT_LIST_DIR}/main.cpp
    ${CMAKE_CURRENT_LIST_DIR}/modules.cpp
    ${CMAKE_CURRENT_LIST_DIR}/motion.cpp
    ${CMAKE_CURRENT_LIST_DIR}/multiplayer.cpp
    ${CMAKE_CURRENT_LIST_DIR}/overlay.cpp
    ${CMAKE_CURRENT_LIST_DIR}/power.cpp
    ${CMAKE_CURRENT_LIST_DIR}/screen_sleep.cpp
    ${CMAKE_CURRENT_LIST_DIR}/settings.cpp
    ${CMAKE_CURRENT_LIST_DIR}/sleep.cpp
    ${CMAKE_CURRENT_LIST_DIR}/system_menu.cpp
    ${CMAKE_CURRENT_LIST_DIR}/usb.cpp
    ${CMAKE_CURRENT_LIST_DIR}/usb_descriptors.c
)

target_link_libraries(BlitHalPico INTERFACE
    hardware_adc hardware_dma hardware_i2c hardware_pio hardware_pwm hardware_spi
    hardware_pll hardware_watchdog hardware_xosc
    pico_multicore pico_stdlib pico_unique_id pico_rand
    tinyusb_device
    FatFsBlitAPI
    LauncherShared
)

target_include_directories(BlitHalPico INTERFACE
    ${CMAKE_CURRENT_LIST_DIR} # for tusb_config
)

target_compile_definitions(BlitHalPico INTERFACE
    PICO_AUDIO_DMA_IRQ=1
)

target_compile_options(BlitHalPico INTERFACE
    -Wno-ignored-qualifiers # pico-sdk generates a lot of these
)

# generate PIO headers (has to be after SDK init)
pico_generate_pio_header(BlitHalPico ${CMAKE_CURRENT_LIST_DIR}/dbi-spi.pio)
pico_generate_pio_header(BlitHalPico ${CMAKE_CURRENT_LIST_DIR}/dbi-8bit.pio)
pico_generate_pio_header(BlitHalPico ${CMAKE_CURRENT_LIST_DIR}/audio/i2s.pio)
pico_generate_pio_header(BlitHalPico ${CMAKE_CURRENT_LIST_DIR}/display/dpi.pio)
pico_generate_pio_header(BlitHalPico ${CMAKE_CURRENT_LIST_DIR}/spi.pio)

# include picovision drivers
if(BLIT_DISPLAY_DRIVER STREQUAL "picovision")
    include(picovision_import.cmake)
endif()

# driver sources
list(TRANSFORM BLIT_INPUT_DRIVER PREPEND ${CMAKE_CURRENT_LIST_DIR}/input/ OUTPUT_VARIABLE INPUT_SOURCES)
list(TRANSFORM INPUT_SOURCES APPEND .cpp)

target_sources(BlitHalPico INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/audio/${BLIT_AUDIO_DRIVER}.cpp
    ${CMAKE_CURRENT_LIST_DIR}/display/${BLIT_DISPLAY_DRIVER}.cpp
    ${INPUT_SOURCES}
    ${CMAKE_CURRENT_LIST_DIR}/led/${BLIT_LED_DRIVER}.cpp
    ${CMAKE_CURRENT_LIST_DIR}/storage/${BLIT_STORAGE_DRIVER}.cpp
    ${CMAKE_CURRENT_LIST_DIR}/usb/${BLIT_USB_DRIVER}.cpp
)

# pull in powman code so the thing can be turned off...
if(PICO_BOARD STREQUAL "pimoroni_tufty2350")
    list(APPEND BLIT_BOARD_LIBRARIES hardware_powman)
    target_sources(BlitHalPico INTERFACE ${CMAKE_CURRENT_LIST_DIR}/board/pimoroni_tufty2350/powman.c)
endif()

# BLIT_INPUT_XXX=1 defines
list(TRANSFORM BLIT_INPUT_DRIVER TOUPPER OUTPUT_VARIABLE INPUT_DEFINES)
list(TRANSFORM INPUT_DEFINES PREPEND BLIT_INPUT_)
target_compile_definitions(BlitHalPico INTERFACE ${INPUT_DEFINES})

if(BLIT_ENABLE_CORE1)
    list(APPEND BLIT_BOARD_DEFINITIONS ENABLE_CORE1)
endif()

# Run .blit games unprivileged behind the MPU (32blit-sdk #91, docs/Sandbox.md).
# Only the loader is affected; off until it has been tested on the console.
option(BLIT_SANDBOX "Sandbox .blit games in the loader (RP2350)" OFF)
if(BLIT_SANDBOX)
    if(NOT PICO_PLATFORM STREQUAL "rp2350-arm-s")
        message(FATAL_ERROR "BLIT_SANDBOX needs PICO_PLATFORM rp2350-arm-s (the Cortex-M33 MPU)")
    endif()
    target_sources(BlitHalPico INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/sandbox.cpp
        ${CMAKE_CURRENT_LIST_DIR}/sandbox_gate.S
    )
    target_compile_definitions(BlitHalPico INTERFACE BLIT_SANDBOX=1)
    target_link_libraries(BlitHalPico INTERFACE hardware_exception)
    add_subdirectory(sandbox_test)
endif()

target_compile_definitions(BlitHalPico INTERFACE ${BLIT_BOARD_DEFINITIONS})
target_link_libraries(BlitHalPico INTERFACE ${BLIT_BOARD_LIBRARIES})

# for enabling stdio_usb
set(BLIT_USB_DRIVER ${BLIT_USB_DRIVER} PARENT_SCOPE)
set(BLIT_BOARD_DEFINITIONS ${BLIT_BOARD_DEFINITIONS} PARENT_SCOPE)
