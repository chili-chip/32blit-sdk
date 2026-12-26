# Host tests for small pieces of the SDK that need no device.
add_executable(save_dir_test save_dir_test.cpp)
target_include_directories(save_dir_test PRIVATE ${CMAKE_CURRENT_LIST_DIR}/../32blit)
add_test(NAME save_dir COMMAND save_dir_test)

# The Android touch controls (layout and hit tests, no SDL needed).
add_executable(touch_layout_test touch_layout_test.cpp ${CMAKE_CURRENT_LIST_DIR}/../32blit-sdl/TouchLayout.cpp)
target_include_directories(touch_layout_test PRIVATE ${CMAKE_CURRENT_LIST_DIR}/../32blit ${CMAKE_CURRENT_LIST_DIR}/../32blit-sdl)
add_test(NAME touch_layout COMMAND touch_layout_test)

# blit::Resolution, on a stand-in device.
add_executable(screen_mode_test screen_mode_test.cpp)
target_link_libraries(screen_mode_test PRIVATE BlitEngine)
add_test(NAME screen_mode COMMAND screen_mode_test)

# The console's framebuffer choice. Windows and macOS have no memalign.
if(NOT WIN32 AND NOT APPLE)
    add_executable(framebuffer_test framebuffer_test.cpp ${CMAKE_CURRENT_LIST_DIR}/../32blit-pico/framebuffer.cpp)
    target_include_directories(framebuffer_test PRIVATE ${CMAKE_CURRENT_LIST_DIR}/../32blit-pico)
    target_compile_definitions(framebuffer_test PRIVATE DISPLAY_WIDTH=128 DISPLAY_HEIGHT=128 DOUBLE_BUFFERED_HIRES=1)
    target_link_libraries(framebuffer_test PRIVATE BlitEngine)
    add_test(NAME framebuffer COMMAND framebuffer_test)
endif()
