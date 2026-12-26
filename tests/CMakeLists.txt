# Host tests for small pieces of the SDK that need no device.
add_executable(save_dir_test save_dir_test.cpp)
target_include_directories(save_dir_test PRIVATE ${CMAKE_CURRENT_LIST_DIR}/../32blit)
add_test(NAME save_dir COMMAND save_dir_test)

# The Android touch controls (layout and hit tests, no SDL needed).
add_executable(touch_layout_test touch_layout_test.cpp ${CMAKE_CURRENT_LIST_DIR}/../32blit-sdl/TouchLayout.cpp)
target_include_directories(touch_layout_test PRIVATE ${CMAKE_CURRENT_LIST_DIR}/../32blit ${CMAKE_CURRENT_LIST_DIR}/../32blit-sdl)
add_test(NAME touch_layout COMMAND touch_layout_test)
